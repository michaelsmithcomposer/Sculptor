#pragma once
#include "lang/types.hpp"
#include "lang/argument.hpp"
#include "lang/grammar/name.hpp"
#include "pathEditor/pathData.hpp"
#include "lang/grammar/field.hpp"

namespace sculptor::lang {    

    inline const vector<string> reserved_names = {
        "if", "else", "for", "in",
    };  

    using PathCallback = std::function<PathData(PathEffects)>;

    struct Runtime {

        Runtime(PathCallback pathCallback) : pathData(pathCallback({})) {}
        
        ScriptResult executeScript(string source);        
        MaybeErrors executeBlock(string_view source);  

        MaybeErrors executeIfStatement(string_view ifSource, optional<string_view> elseSource, bool predicate);
        MaybeErrors executeForStatement(string_view source, string name, optional<string> indexName, List list);    
        Result<> executeAssignment(string name, Value value);
        
        Result<Arguments, Errors> resolveArguments(string name, RawArguments arguments, Signature signature);
        MaybeValue tryFunctionCall(string name, RawArguments arguments);    
        MaybeValue accessField(Value value, Field field);
        MaybeValue accessFieldList(MaybeValue value, vector<Field> fields);

        MaybeValue error(string message, const char* start, const char* end);
        MaybeValue typeError(string name, Arguments& arguments);        
        
        string source;

        PathCallback pathCallback;
        PathData pathData;

        unordered_map<string, Value> variables;
        unordered_map<string, Value> inputs;        
        vector<ObjectState> objects;
        vector<string> log;

        template <typename T>
        MaybeErrors parse(string_view source) {
            auto input = lexy::string_input(source.data(), source.data() + source.size());
            Errors syntaxErrors;
            auto errorCallback = lexy::callback<void>([&](auto& _, auto& err) { syntaxErrors.push_back({ "syntax error", size_t(err.position() - this->source.data()), size_t(err.position() + 1 - this->source.data()) }); });
            auto parse = lexy::parse<T>(input, *this, errorCallback);
            if (parse) return parse.value();
            return Err(syntaxErrors);
        }
         
    };



}