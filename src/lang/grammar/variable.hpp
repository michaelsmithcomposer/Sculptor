#pragma once
#include "lang/types.hpp"
#include "lang/grammar/identifier.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    struct expression;

    struct variable_access {
        static constexpr auto rule = dsl::peek(dsl::p<identifier>) >> (dsl::position + dsl::p<identifier> + dsl::position);
        static constexpr auto value = lexy::callback_with_state<MaybeValue>(
            [](Runtime& runtime, const char* start, Identifier id, const char* end) -> MaybeValue {
                return runtime.doVariableAccess(id);
            }
        );
    };    

    struct variable_assignment {
        static constexpr auto rule = dsl::peek(id + dsl::whitespace(dsl::ascii::space) + dsl::lit_c<'='>) >> (dsl::position + dsl::p<identifier> + dsl::lit_c<'='> + dsl::recurse<expression> + dsl::position);
        
        static constexpr auto value = lexy::callback_with_state<MaybeValue>(
            [](Runtime& runtime, const char* start, Identifier id, MaybeValue maybeValue, const char* end) -> MaybeValue {
                GEODE_UNWRAP_INTO(Value value, maybeValue);    
                return runtime.doVariableAssignment(id, value);
            }
        );
    };


}