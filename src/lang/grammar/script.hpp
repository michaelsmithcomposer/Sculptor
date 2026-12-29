#pragma once
#include "lang/types.hpp"
#include "lang/grammar/block.hpp"


namespace sculptor::lang {

    struct script {
        static constexpr auto whitespace = dsl::ascii::space;
        static constexpr auto rule = dsl::p<name> + dsl::position + dsl::p<block>;
        static constexpr auto value = lexy::callback_with_state<ScriptResult>(
            [](Runtime& runtime, string, const char* start, MaybeErrors result) -> ScriptResult {
                size_t startIndex = runtime.indexOf(start);
                return result.map([&]() { 
                    return ScriptParse{
                        std::move(runtime.inputs), 
                        std::move(runtime.objects), 
                        std::move(runtime.log),
                        startIndex
                    }; 
                });
            }
        );
    };

}