#pragma once
#include "lang/types.hpp"
#include "lang/argument.hpp"
#include "lang/grammar/name.hpp"
#include "pathEditor/pathData.hpp"

namespace sculptor::lang {        

    struct Runtime {

        Runtime(PathData pathData) : pathData(pathData) {}
        
        ScriptResult doScript(string source);        
        MaybeErrors doBlock(string_view source);         
        
        MaybeValue doVariableAssignment(Identifier id, Value value);
        MaybeValue doVariableAccess(Identifier id);
        MaybeValue doFieldAssignment(Identifier id, vector<Identifier> fields, Value value);
        MaybeValue doFieldAccess(Value value, vector<Identifier> fields);
        MaybeValue doListIndex(Value value, vector<Index> indices);
        MaybeValue doFunctionCall(string name, RawArguments arguments);    
        MaybeErrors doIfStatement(string_view ifSource, optional<string_view> elseSource, bool predicate);
        MaybeErrors doForStatement(string_view source, string name, optional<string> indexName, List list); 
        
        Result<Arguments, Errors> resolveArguments(string name, RawArguments arguments, Signature signature);        

        size_t indexOf(const char* position);
        MaybeValue error(string message, const char* start, const char* end);
        MaybeValue typeError(string name, Arguments& arguments);        
        
        string source;
        
        PathData pathData;

        unordered_map<string, Value> variables;
        vector<Input> inputs;        
        vector<ObjectState> objects;
        vector<string> log;

        int seed = 0;

        template <typename T, typename R>
        R parse(string_view source) {
            auto input = lexy::string_input(source.data(), source.data() + source.size());
            Errors syntaxErrors;
            auto errorCallback = lexy::callback<void>([&](auto& _, auto& err) { syntaxErrors.push_back({ "syntax error", size_t(err.position() - this->source.data()), size_t(err.position() + 1 - this->source.data()) }); });
            auto parse = lexy::parse<T>(input, *this, errorCallback);
            if (parse) return parse.value();
            return Err(syntaxErrors);
        }
         
    };

    inline const vector<string> reserved_names = {
        "if", "else", "for", "in",
    };  

    inline const unordered_map<string, Value> constants = {
        {"BG", ColorChannel{1000}},
        {"G1", ColorChannel{1000}},
        {"LINE_COLOR", ColorChannel{1000}},
        {"3DL", ColorChannel{1000}},
        {"OBJ", ColorChannel{1000}},
        {"P1", ColorChannel{1000}},
        {"P2", ColorChannel{1000}},
        {"LBG", ColorChannel{1000}},
        {"G2", ColorChannel{1000}},
        {"BLACK", ColorChannel{1000}},
        {"WHITE", ColorChannel{1000}},
        {"LIGHTER", ColorChannel{1000}},
        {"MG", ColorChannel{1000}},
        {"MG2", ColorChannel{1000}},

        {"BLOCK", ObjectId{1}},
        {"SQUARE", ObjectId{211}},
        {"HALF_SQUARE", ObjectId{916}},
        {"QUARTER_SQUARE", ObjectId{917}},
        {"CIRCLE", ObjectId{3621}},
        {"BIG_CIRCLE", ObjectId{3637}},
        {"QUARTER_CIRCLE", ObjectId{1764}},
        {"LINE", ObjectId{1764}},
        {"THICK_LINE", ObjectId{1764}},
        {"GLOW", ObjectId{1764}},
        {"HALF_GLOW", ObjectId{1764}},
        {"QUARTER_GLOW", ObjectId{1764}},
        {"TRIANGLE", ObjectId{693}}        
    };



}