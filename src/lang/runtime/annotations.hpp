#pragma once
#include "lang/types.hpp"
#include "lang/argument.hpp"

namespace sculptor::lang {

    struct Runtime;

    struct Annotation {    
        string name;
        vector<string> idSignature;
        std::function<Signature(IdArguments)> resolveSignature;
        std::function<MaybeErrors(Runtime&, IdArguments, Arguments)> body;
    };

    inline unordered_map<string, Annotation> annotations = {};

    inline void registerAnnotation(Annotation annotation) {
        annotations[annotation.name] = annotation;
    }

    void registerAnnotations();
    
}