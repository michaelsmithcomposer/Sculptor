#pragma once
#include "lang/types.hpp"
#include "lang/argument.hpp"
#include "lang/grammar/name.hpp"
#include "lib/pathData.hpp"

namespace sculptor::lang {        

    struct Runtime {

        Runtime(PathData pathData) { constants["PATH"] = pathData; }
        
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
        
        MaybeValue getValueField(const Value& value, Identifier id);
        MaybeErrors setValueField(Value& value,  Identifier id, const Value& fieldValue);
        MaybeErrors setValueFields(Value& value, const std::span<Identifier>& fields, const Value& fieldValue);

        size_t indexOf(const char* position);
        MaybeValue error(string message, const char* start, const char* end);
        MaybeValue typeError(string name, Arguments& arguments);        
        
        string source;        

        unordered_map<string, Value> variables;
        unordered_map<string, Value> constants = {
            {"BG", ColorChannel{1000}},
            {"G1", ColorChannel{1001}},
            {"LINE_COLOR", ColorChannel{1002}},
            {"3DL", ColorChannel{1003}},
            {"OBJ", ColorChannel{1004}},
            {"P1", ColorChannel{1005}},
            {"P2", ColorChannel{1006}},
            {"LBG", ColorChannel{1007}},
            {"G2", ColorChannel{1009}},
            {"BLACK", ColorChannel{1010}},
            {"WHITE", ColorChannel{1011}},
            {"LIGHTER", ColorChannel{1012}},
            {"MG", ColorChannel{1013}},
            {"MG2", ColorChannel{1014}},

            {"BLOCK", ObjectId{1}},
            {"SQUARE", ObjectId{211}},
            {"HALF_SQUARE", ObjectId{916}},
            {"QUARTER_SQUARE", ObjectId{917}},
            {"CIRCLE", ObjectId{3621}},
            {"BIG_CIRCLE", ObjectId{3637}},
            {"QUARTER_CIRCLE", ObjectId{1764}},
            {"LINE", ObjectId{1753}},
            {"THICK_LINE", ObjectId{1756}},
            {"GLOW", ObjectId{1888}},
            {"HALF_GLOW", ObjectId{1886}},
            {"QUARTER_GLOW", ObjectId{1887}},
            {"TRIANGLE", ObjectId{693}}  
        };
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


}