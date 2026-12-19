#include "runtime.hpp"
#include "lang/grammar/expression.hpp"
#include "lang/grammar/script.hpp"
#include "lang/runtime/functions.hpp"
#include "lang/runtime/metaDirectives.hpp"

namespace sculptor::lang {   
    
    ScriptResult Runtime::executeScript(string source) {
        this->source = std::move(source);                  
        return parse<script>(this->source).map([this]() { return ScriptParse{this->objects, this->log}; });               
    }    

    MaybeErrors Runtime::executeBlock(string_view source) {
        if (source.empty()) return Ok();
        return parse<block>(source);
    }   

    MaybeErrors Runtime::executeIfStatement(string_view ifSource, optional<string_view> elseSource, bool predicate) {
        if (predicate) return executeBlock(ifSource);
        else return elseSource ? executeBlock(*elseSource) : Ok();
    }

    MaybeErrors Runtime::executeForStatement(string_view source, string name, optional<string> indexName, List list) {
        for (int i = 0; i < list.elements.size(); i++) {             
            variables[name] = list.elements[i];
            if (indexName) variables[*indexName] = static_cast<float>(i);
            GEODE_UNWRAP(executeBlock(source));            
        }
        return Ok();
    }  
    Result<> Runtime::executeAssignment(string name, Value value) {
        if (std::ranges::contains(reserved_names, name)) return Err("reserved name: {}");
        if (inputs.contains(name)) return Err("cannot assign to input: {}");
        variables[name] = value;
        return Ok();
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
            bool named = arguments.front().name.has_value();
            Errors errors;
            for (int i = 0; i < argumentCount; i++) {
                RawArgument argument = arguments[i];
                if (argument.name.has_value() != named) return error(fmt::format("{}: received mix of named and positional arguments", name), argument.start, argument.end).asErr();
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
    
    MaybeValue Runtime::tryFunctionCall(string name, RawArguments arguments) {
        if (!functions.contains(name)) return error(fmt::format("unknown function: {}", name), nullptr, nullptr);
        Function function = functions.at(name);
        Result<Arguments, Errors> r = resolveArguments(name, arguments, function.signature);
        if (r.isErr()) return r.asErr();
        return function.body(*this, r.unwrap());
    }

    MaybeValue Runtime::accessField(Value value, Field field) {
        optional<Value> result = std::visit(
            overloaded {
                [&](Point value) -> optional<Value> {
                    if (field.name == "x") return static_cast<float>(value.x);
                    if (field.name == "y") return static_cast<float>(value.y);
                    return nullopt;                    
                },
                [&](Line value) -> optional<Value> {
                    if (field.name == "a") return value.a;
                    if (field.name == "b") return value.b;
                    return nullopt; 
                },
                [&](Triangle value) -> optional<Value> {
                    if (field.name == "a") return value.a;
                    if (field.name == "b") return value.b;
                    if (field.name == "c") return value.c;
                    return nullopt; 
                },
                [&](Box value) -> optional<Value> {
                    if (field.name == "a") return value.a;
                    if (field.name == "b") return value.b;
                    if (field.name == "width") return value.width;					
                    return nullopt; 
                },
                [&](Transform value) -> optional<Value> {
                    if (field.name == "position") return value.position;
                    if (field.name == "rotation") return value.rotation;
                    if (field.name == "scale") return value.scale; 
                    if (field.name == "flipX") return value.flipX;
                    if (field.name == "flipY") return value.flipY;
                    return nullopt; 
                },
                [&](auto) -> optional<Value> {
                    return nullopt; 
                }
            },
            value
        );
        if (result) return Ok(*result);
        return error(fmt::format("{} has no field {}", typeName(value), field.name), field.start, field.end);
    }
    MaybeValue Runtime::accessFieldList(MaybeValue value, vector<Field> fields) {
		GEODE_UNWRAP_INTO(Value v, value);
		for (auto field : fields) {			
			GEODE_UNWRAP_INTO(v, accessField(v, field));
		}
		return Ok(v);
	}

    MaybeValue Runtime::error(string message, const char* start, const char* end) {
        return Err(Errors{{ std::move(message), size_t(start - source.data()), size_t(end - source.data()) }});
    }
    MaybeValue Runtime::typeError(string name, Arguments& arguments) {
        auto [start, end] = arguments.position();
        return error(fmt::format("function \"{}\" does not take arguments: ({})", name, arguments.typeNames()), start, end);
    }


}