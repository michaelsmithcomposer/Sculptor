#pragma once
#include "lang/types.hpp"
#include "lang/argument.hpp"

namespace sculptor::lang {    

    inline const vector<string> reserved_names = {
        "if", "else", "for", "in",
    };

    struct Runtime {

        Result<> executeAssignment(string name, Value value);
        MaybeErrors executeBlock(string_view source);        
        MaybeErrors executeIfStatement(string_view ifSource, optional<string_view> elseSource, bool predicate);
        MaybeErrors executeForStatement(string_view source, string name, optional<string> indexName, List list);               
        MaybeValue tryFunctionCall(string name, RawArguments arguments);

        string getLog();

        unordered_map<string, Value> variables;
        unordered_map<string, Value> inputs;
        vector<string> log;
        vector<ObjectState> objects;
       
    };

}