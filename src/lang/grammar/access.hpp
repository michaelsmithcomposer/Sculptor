#pragma once
#include "lang/types.hpp"
#include "lang/grammar/identifier.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    struct variable_access {
        static constexpr auto rule = dsl::peek(dsl::p<identifier>) >> (dsl::position + dsl::p<identifier> + dsl::position);
        static constexpr auto value = lexy::callback_with_state<MaybeValue>(
            [](Runtime& runtime, const char* start, string name, const char* end) -> MaybeValue {
                if (runtime.variables.contains(name)) {
                    return Ok(runtime.variables.at(name));
                }
                if (runtime.inputs.contains(name)) {
                    //
                    return Ok(runtime.inputs.at(name));
                }
                return Err(Errors{{ fmt::format("unknown variable or input: {}", name), start, end }});
            }
        );
    };


}