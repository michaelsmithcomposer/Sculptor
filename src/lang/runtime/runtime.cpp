#include "runtime.hpp"
#include "lang/grammar/expression.hpp"
#include "lang/grammar/script.hpp"
#include "lang/runtime/functions.hpp"
#include "lang/runtime/annotations.hpp"

namespace sculptor::lang {   
    
    ScriptResult Runtime::doScript(string source) {
        this->source = std::move(source);                  
        return parse<script, ScriptResult>(this->source);           
    }   
    MaybeErrors Runtime::doBlock(string_view source) {
        if (source.empty()) return Ok();
        return parse<block, MaybeErrors>(source);
    }   


    MaybeValue Runtime::doVariableAssignment(Identifier id, Value value) {
        if (std::ranges::contains(reserved_names, id.name)) return error(fmt::format("cannot assign to reserved identifier: {}", id.name), id.start, id.end);
        if (constants.contains(id.name)) return error(fmt::format("cannot assign to constant: {}", id.name), id.start, id.end);
        for (const auto& input : inputs) {
            if (input.name == id.name) return error(fmt::format("cannot assign to input: {}", id.name), id.start, id.end);
        }        
        variables[id.name] = value;
        return Ok(std::monostate{});
    }
    MaybeValue Runtime::doVariableAccess(Identifier id) {
        if (constants.contains(id.name)) {
            return Ok(constants.at(id.name));
        }        
        for (const auto& input : inputs) {
            if (input.name == id.name) {
                return Ok(input.value);
            }
        }     
        if (variables.contains(id.name)) {
            return Ok(variables.at(id.name));
        }           
        return error(fmt::format("unknown variable or input: {}", id.name), id.start, id.end);
    }
    MaybeValue Runtime::doFieldAssignment(Identifier id, vector<Identifier> fields, Value value) {       
        if (!variables.contains(id.name)) return error(fmt::format("cannot set field of unknown variable: {}", id.name), fields.front().start, fields.front().end).asErr();
        Value base = variables[id.name];
        Value next = base;
        for (int i = 0; i < fields.size() - 1; i++) {
            auto field = fields[i];
            GEODE_UNWRAP_INTO(next, getValueField(next, field.name).mapErr([&](auto) { return error(fmt::format("{} has no field {}", typeName(next), field.name), field.start, field.end).unwrapErr();}));
        }
        auto field = fields.back();
        if (setValueFields(base, fields, value).isOk()) {
            variables[id.name] = base;
            return Ok(std::monostate{});
        }        
        return error(fmt::format("{} has no field {} of type {}", typeName(base), field.name, typeName(value)), field.start, field.end).asErr();             
    }
    MaybeValue Runtime::doFieldAccess(Value value, vector<Identifier> fields) {
		Value v = value;
		for (auto field : fields) {			
			GEODE_UNWRAP_INTO(v, getValueField(v, field.name).mapErr([&](auto) { return error(fmt::format("{} has no field {}", typeName(v), field.name), field.start, field.end).unwrapErr();}));
		}
		return Ok(v);
	}
    MaybeValue Runtime::doListIndex(Value value, vector<Index> indices) {
        Value v = value;            
        for (auto& index : indices) {
            GEODE_UNWRAP_INTO(List list, as<List>(v).mapErr([&](auto) { return error(fmt::format("expected list"), index.start, index.end).unwrapErr(); }));  
            GEODE_UNWRAP_INTO(float f, as<float>(index.value).mapErr([&](auto) { return error(fmt::format("list index: expected number"), index.start, index.end).unwrapErr(); }));
            int i = static_cast<int>(f);
            if (i < 0 || i >= list.elements.size()) return error(fmt::format("list index: {} out of bounds", i), index.start, index.end).asErr();
            v = list.elements[i];
        }            
        return Ok(v);
    }
    MaybeValue Runtime::doFunctionCall(string name, RawArguments arguments) {
        if (!functions.contains(name)) return error(fmt::format("unknown function: {}", name), nullptr, nullptr);
        Function function = functions.at(name);
        Result<Arguments, Errors> r = resolveArguments(name, arguments, function.signature);
        if (r.isErr()) return r.asErr();
        return function.body(*this, r.unwrap());
    }   
    Result<Arguments, Errors> Runtime::resolveArguments(string name, RawArguments arguments, Signature signature) {        
        int argumentCount = arguments.size();
        int count = signature.size();
        if (argumentCount > count) {                
            auto argument = arguments[signature.size()];
            return error(fmt::format("{}: expected {} arguments, got {}", name, count, argumentCount), argument.start, argument.end).asErr();
        }

        vector<Argument> resolved;
        vector<bool> found(count, false);
        for (auto& [n, value] : signature) {
            resolved.push_back({ n, value, nullptr, nullptr });
        }

        if (!arguments.empty()) {
            bool seenNamed = false;
            Errors errors;
            for (int i = 0; i < argumentCount; i++) {
                RawArgument argument = arguments[i];
                bool named = argument.name.has_value();
                if (!named && seenNamed) return error(fmt::format("{}: positional argument cannot follow a named argument", name), argument.start, argument.end).asErr();
                seenNamed = seenNamed || named;
                                
                int slot = i;                
                if (named) {
                    optional<int> s = signatureIndex(signature, *argument.name);
                    if (s) { 
                        slot = *s ;
                    } else {
                        errors.append_range(error(fmt::format("{}: unknown argument {}", name, *argument.name), argument.start, argument.end).unwrapErr());
                        continue;
                    }                     
                    if (found[slot]) {
                        errors.append_range(error(fmt::format("{}: duplicated argument {}", name, *argument.name), argument.start, argument.end).unwrapErr());
                        continue;
                    }
                }
                found[slot] = true;
                if (errors.empty()) {
                    GEODE_UNWRAP_INTO(Value value, argument.value);
                    resolved[slot] = { signature[slot].first, value, argument.start, argument.end };
                }                    
            }
            if (!errors.empty()) {
                return Err(errors);
            }
        }        
        return Ok(resolved);
    }
    


   
    MaybeErrors Runtime::doIfStatement(string_view ifSource, optional<string_view> elseSource, bool predicate) {
        if (predicate) return doBlock(ifSource);
        else return elseSource ? doBlock(*elseSource) : Ok();
    }

    MaybeErrors Runtime::doForStatement(string_view source, string name, optional<string> indexName, List list) {
        for (int i = 0; i < list.elements.size(); i++) {             
            variables[name] = list.elements[i];
            if (indexName) variables[*indexName] = static_cast<float>(i);
            GEODE_UNWRAP(doBlock(source));            
        }
        return Ok();
    }  

    size_t Runtime::indexOf(const char* position) {
        return size_t(position - source.data());
    }
    MaybeValue Runtime::error(string message, const char* start, const char* end) {
        return Err(Errors{{ std::move(message), indexOf(start), indexOf(end) }});
    }
    MaybeValue Runtime::typeError(string name, Arguments& arguments) {
        auto [start, end] = arguments.position();
        return error(fmt::format("function \"{}\" does not take arguments: ({})", name, arguments.typeNames()), start, end);
    }


}