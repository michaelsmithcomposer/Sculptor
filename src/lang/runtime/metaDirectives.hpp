#pragma once
#include "lang/types.hpp"
#include "lang/argument.hpp"

namespace sculptor::lang {

    struct Runtime;

    struct MetaDirective {    
        string name;
        vector<string> idSignature;
        std::function<Signature(IdArguments)> resolveSignature;
        std::function<MaybeErrors(Runtime&, IdArguments, Arguments)> body;
    };

    inline unordered_map<string, MetaDirective> metaDirectives = {};

    inline void registerMetaDirective(MetaDirective directive) {
        metaDirectives[directive.name] = directive;
    }

    void registerMetaDirectives();
    
}