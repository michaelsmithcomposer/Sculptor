#pragma once
#include "lang/types.hpp"
#include "lang/argument.hpp"

namespace sculptor::lang {

    struct Runtime;

    struct Function {        
        string name;
        Signature signature;
        std::function<MaybeValue(Runtime&, Arguments)> body;
    };

    inline unordered_map<string, Function> functions = {};

    inline void fn(Function function) {
        functions[function.name] = function;
    }

    void registerFunctions();
    void registerOperatorFunctions();
    void registerTrigFunctions();
    void registerMathFunctions();
    void registerConstructorFunctions();
    void registerPathFunctions();
    void registerMiscFunctions();
    void registerVectorFunctions();
    void registerListFunctions();

}