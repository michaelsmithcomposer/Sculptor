#include "runtime.hpp"
#include "lang/grammar/expression.hpp"
#include "lang/grammar/block.hpp"
#include "lang/runtime/functions.hpp"

namespace sculptor::lang {     

    Result<> Runtime::executeAssignment(string name, Value value) {
        if (std::ranges::contains(reserved_names, name)) return Err("reserved name: {}");
        if (inputs.contains(name)) return Err("cannot assign to input: {}");
        variables[name] = value;
        return Ok();
    }

    MaybeErrors Runtime::executeBlock(string_view source) {
        if (source.empty()) return Ok();
        auto input = lexy::string_input(source.data(), source.data() + source.size());
        Errors syntaxErrors;
        auto errorCallback = lexy::callback<void>(
            [&](auto& _, auto& err) {
                syntaxErrors.push_back({ "syntax error", err.position(), err.position() + 1 });
            }
        );
        auto parse = lexy::parse<block>(input, *this, errorCallback);
        if (parse) {
            return parse.value();
        }
        return Err(syntaxErrors);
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
    
    MaybeValue Runtime::tryFunctionCall(string name, RawArguments arguments) {
        if (!functions.contains(name)) return Err(Errors{{ fmt::format("unknown function: {}", name), nullptr, nullptr }});
        Function function = functions.at(name);
        Result<Arguments, Errors> r = resolveArguments(name, arguments, function.signature);
        if (r.isErr()) return r.asErr();
        return function.body(*this, r.unwrap());
    }

    string Runtime::getLog() {        
        if (log.empty()) return "";        
        string result = log.front();
        for (int i = 1; i < log.size(); i++) {
            result.append(fmt::format("; {}", log[i]));
        }  
        return result;        
    }


}