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
        for (const auto& input : inputs) { if (input.name == id.name) return error(fmt::format("cannot assign to input: {}", id.name), id.start, id.end); }  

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
        if (constants.contains(id.name)) return error(fmt::format("cannot set field of constant: {}", id.name), id.start, id.end);
        for (const auto& input : inputs) { if (input.name == id.name) return error(fmt::format("cannot set field of input: {}", id.name), id.start, id.end); } 
        if (!variables.contains(id.name)) return error(fmt::format("cannot set field of unknown variable: {}", id.name), fields.front().start, fields.front().end).asErr(); 

        Value base = variables[id.name];
        Value next = base;
        for (int i = 0; i < fields.size() - 1; i++) {
            auto field = fields[i];
            GEODE_UNWRAP_INTO(next, getValueField(next, field));
        }
        auto field = fields.back();
        return setValueFields(base, fields, value).map([&](){ variables[id.name] = base; return std::monostate{}; });                        
    }
    MaybeValue Runtime::doFieldAccess(Value value, vector<Identifier> fields) {
		Value v = value;
		for (auto field : fields) {			
			GEODE_UNWRAP_INTO(v, getValueField(v, field));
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

    MaybeValue Runtime::getValueField(const Value& value, Identifier id) {
        auto fieldError = [&]() -> MaybeValue {
            return error(fmt::format("{} has no field {}", typeName(value), id.name), id.start, id.end);     
        };
        return std::visit(
            overloaded {
                [&](Point value) -> MaybeValue {
                    if (id.name == "x") return Ok(static_cast<float>(value.x));
                    if (id.name == "y") return Ok(static_cast<float>(value.y));
                    return fieldError();               
                },
                [&](Line value) -> MaybeValue {
                    if (id.name == "a") return Ok(value.a);
                    if (id.name == "b") return Ok(value.b);
                    return fieldError();  
                },
                [&](Triangle value) -> MaybeValue {
                    if (id.name == "a") return Ok(value.a);
                    if (id.name == "b") return Ok(value.b);
                    if (id.name == "c") return Ok(value.c);
                    return fieldError();   
                },
                [&](Box value) -> MaybeValue {
                    if (id.name == "a") return Ok(value.a);
                    if (id.name == "b") return Ok(value.b);
                    if (id.name == "width") return Ok(value.width);					
                    return fieldError();   
                },
                [&](PathData value) -> MaybeValue {
                    if (id.name == "points") return listFromVector<Point>(value.points);
                    if (id.name == "edges") return listFromVector<Line>(value.edges);
                    if (id.name == "triangles") return listFromVector<Triangle>(value.triangles);
                    if (id.name == "paths") {
                        List list;
                        for (const auto& path : value.paths) {                            
                            GEODE_UNWRAP_INTO(Value inner, listFromVector<Point>(path.points));
                            list.elements.push_back(inner);                           
                        }                        
                        return Ok(list);
                    }
                    if (id.name == "polygons") {
                        List list;
                        for (const auto& path : value.polygons) {                            
                            GEODE_UNWRAP_INTO(Value inner, listFromVector<Point>(path.points));
                            list.elements.push_back(inner);                           
                        }                        
                        return Ok(list);
                    }			
                    return fieldError();   
                },
                [&](Transform value) -> MaybeValue {
                    if (id.name == "position") return Ok(value.position);
                    if (id.name == "rotation") return Ok(value.rotation);
                    if (id.name == "scale") return Ok(value.scale); 
                    if (id.name == "flipX") return Ok(value.flipX);
                    if (id.name == "flipY") return Ok(value.flipY);
                    return fieldError();  
                },
                [&](Color value) -> MaybeValue {
                    if (id.name == "r") return Ok(value.r);
                    if (id.name == "g") return Ok(value.g);
                    if (id.name == "b") return Ok(value.b);                    
                    return fieldError();  
                },
                [&](Hsv value) -> MaybeValue {
                    if (id.name == "h") return Ok(value.h);
                    if (id.name == "s") return Ok(value.s);
                    if (id.name == "v") return Ok(value.v); 
                    if (id.name == "absS") return Ok(value.absS);
                    if (id.name == "absV") return Ok(value.absV);
                    return fieldError();  
                },
                [&](auto) -> MaybeValue {
                    return fieldError();   
                }
            },
            value
        );
    }

    MaybeErrors Runtime::setValueField(Value& value, Identifier id, const Value& fieldValue) {
        auto fieldError = [&]() -> MaybeErrors {
            return error(fmt::format("{} has no field {} of type {}", typeName(value), id.name, typeName(fieldValue)), id.start, id.end).asErr();     
        };        
        auto set = [&](auto& target) -> MaybeErrors {
            auto r = as<std::remove_cvref_t<decltype(target)>>(fieldValue);
            if (r.isErr()) return fieldError();
            target = r.unwrap();
            return Ok();
        };
        return std::visit(
            overloaded {
                [&](Point& value) -> MaybeErrors {
                    if (id.name == "x") { return set(value.x); };
                    if (id.name == "y") { return set(value.y); };  
                    return fieldError();                                     
                },
                [&](Line& value) -> MaybeErrors {
                    if (id.name == "a") { return set(value.a); };
                    if (id.name == "b") { return set(value.b); };  
                    return fieldError();  
                },
                [&](Triangle& value) -> MaybeErrors {
                    if (id.name == "a") { return set(value.a); };
                    if (id.name == "b") { return set(value.b); };  
                    if (id.name == "c") { return set(value.c); };  
                    return fieldError();   
                },
                [&](Box& value) -> MaybeErrors {
                    if (id.name == "a") { return set(value.a); };
                    if (id.name == "b") { return set(value.b); };  
                    if (id.name == "width") { return set(value.width); };  
                    return fieldError(); 
                },
                [&](Transform& value) -> MaybeErrors {
                    if (id.name == "position") { return set(value.position); };
                    if (id.name == "rotation") { return set(value.rotation); };  
                    if (id.name == "scale") { return set(value.scale); };  
                    if (id.name == "flipX") { return set(value.flipX); };  
                    if (id.name == "flipY") { return set(value.flipY); };  
                    return fieldError(); 
                },
                [&](Color& value) -> MaybeErrors {
                    if (id.name == "r") { return set(value.r); };
                    if (id.name == "g") { return set(value.g); };  
                    if (id.name == "b") { return set(value.b); };  
                    return fieldError();  
                },
                [&](Hsv& value) -> MaybeErrors {
                    if (id.name == "h") { return set(value.h); };
                    if (id.name == "s") { return set(value.s); };  
                    if (id.name == "v") { return set(value.v); };  
                    if (id.name == "absS") { return set(value.absS); };  
                    if (id.name == "absV") { return set(value.absV); };  
                    return fieldError(); 
                },
                [&](auto) -> MaybeErrors {
                    return fieldError(); 
                }
            },
            value
        );
    }  

    MaybeErrors Runtime::setValueFields(Value& value, const std::span<Identifier>& fields, const Value& fieldValue) {
        auto field = fields.front();
        if (fields.size() == 1) return setValueField(value, field, fieldValue);      
        GEODE_UNWRAP_INTO(Value inner, getValueField(value, field));
        GEODE_UNWRAP(setValueFields(inner, fields.subspan(1), fieldValue));            
        return setValueField(value, field, inner);            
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