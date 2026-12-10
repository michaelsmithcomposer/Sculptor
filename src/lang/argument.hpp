#pragma once 
#include "lang/types.hpp"

namespace sculptor::lang {

    struct RawArgument {
        optional<string> name;
        MaybeValue value;
        const char* start;
        const char* end;
    };
    using RawArguments = vector<RawArgument>;

    struct Argument {
        string name;
        Value value;
        const char* start;
        const char* end;
    };
    struct Arguments {       
        Value get(string name) {
            for (const auto& argument : arguments) {
                if (argument.name == name) return argument.value;
            }
            return std::monostate{};
        }        
        pair<const char*, const char*> position() {
            if (arguments.empty()) return {nullptr, nullptr};
            const char* start = std::ranges::min(arguments, {}, &Argument::start).start;
            const char* end = std::ranges::max(arguments, {}, &Argument::end).end;
            return {start, end};
        }      
        template <class... Ts>
        optional<std::tuple<const Ts&...>> as() {
            size_t i = 0;
            std::tuple<const Ts*...> ptrs = { std::get_if<Ts>(&arguments[i++].value)... };
            bool ok = std::apply([](auto*... p) { return (p && ...); }, ptrs);
            if (!ok) return nullopt;
            return std::apply([](auto*... p) { return std::tuple<const Ts&...>{ *p... }; }, ptrs);
        }        
        Errors error(string name) {
            string types = arguments.empty() ? "" : typeOf(arguments.front().value);
            for (int i = 1; i < arguments.size(); i++) {
                types.append(fmt::format(", {}", typeOf(arguments[i].value)));
            }
            auto [start, end] = position();
            return {{ fmt::format("function \"{}\" does not take arguments ({})", name, types), start, end }};
        }
        vector<Argument> arguments;
    };

    struct IdArgument {
        string name;
        string value;
        const char* start;
        const char* end;
    };
    struct IdArguments {        
        vector<IdArgument> arguments;
    };

    struct Runtime;

    using Signature = vector<pair<string, Value>>;   

    inline optional<int> signatureIndex(Signature signature, string name) {
        for (int i = 0; i < signature.size(); i++) {
            if (signature[i].first == name) return i;
        }
        return nullopt;
    }

    inline Result<Arguments, Errors> resolveArguments(string name, RawArguments arguments, Signature signature) {        
        int argumentCount = arguments.size();
        int count = signature.size();
        if (argumentCount > count) {                
            auto argument = arguments[signature.size()];
            return Err(Errors{{ fmt::format("{}: expected {} arguments, got {}", name, count, argumentCount), argument.start, argument.end }});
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
                if (argument.name.has_value() != named) return Err(Errors{{ fmt::format("{}: received mix of named and positional arguments", name), argument.start, argument.end }});
                int slot = i;                
                if (named) {
                    optional<int> s = signatureIndex(signature, *argument.name);
                    if (s) { 
                        slot = *s ;
                    } else {
                        errors.push_back({ fmt::format("{}: unknown argument {}", name, *argument.name), argument.start, argument.end });
                        continue;
                    }                     
                    if (found[slot]) {
                        errors.push_back({ fmt::format("{}: duplicated argument {}", name, *argument.name), argument.start, argument.end });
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

    inline Result<IdArguments> resolveIdArguments(string name, vector<string> arguments, vector<string> signature) {
        int count = arguments.size();
        if (count != signature.size()) return Err("#{}: expected {} arguments, got {}", name, signature.size(), count); 
		vector<IdArgument> resolved;
		for (int i = 0; i < count; i++) {
			resolved.push_back({ signature.at(i), arguments.at(i) });
		}
		return Ok(resolved);
    }
}