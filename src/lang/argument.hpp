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
        vector<Argument> arguments;

        Value get(string name) {
            for (const auto& argument : arguments) {
                if (argument.name == name) return argument.value;
            }
            return std::monostate{};
        }      
        const Argument& getArgument(string name) {
            for (const auto& argument : arguments) {
                if (argument.name == name) return argument;
            }
            return arguments.front();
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

        string typeNames() {
            string result = arguments.empty() ? "" : typeName(arguments.front().value);
            for (int i = 1; i < arguments.size(); i++) {
                result.append(fmt::format(", {}", typeName(arguments[i].value)));
            }
            return result;            
        }

        
    };

    struct IdArgument {
        string name;
        string value;
        const char* start;
        const char* end;
    };
    struct IdArguments {        
        vector<IdArgument> arguments;

        string get(string name) {
            for (const auto& argument : arguments) {
                if (argument.name == name) return argument.value;
            }
            return "";
        }   
    };

    struct Runtime;

    using Signature = vector<pair<string, Value>>;   

    inline optional<int> signatureIndex(Signature signature, string name) {
        for (int i = 0; i < signature.size(); i++) {
            if (signature[i].first == name) return i;
        }
        return nullopt;
    } 

    inline Result<IdArguments> resolveIdArguments(string name, vector<Identifier> arguments, vector<string> signature) {
        int count = arguments.size();
        if (count != signature.size()) return Err("#{}: expected {} arguments, got {}", name, signature.size(), count); 
		vector<IdArgument> resolved;
		for (int i = 0; i < count; i++) {
			resolved.push_back({ signature.at(i), arguments.at(i).name });
		}
		return Ok(resolved);
    }
}