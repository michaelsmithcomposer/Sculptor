#pragma once
#include "lang/types.hpp"
#include "lang/grammar/identifier.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    struct expression;

    struct assignment {
        static constexpr auto rule = [] {
            return dsl::peek(id + dsl::whitespace(dsl::ascii::space) + dsl::lit_c<'='>) >> (dsl::position + dsl::p<identifier> + dsl::lit_c<'='> + dsl::recurse<expression> + dsl::position);
        }();
        static constexpr auto value = lexy::callback_with_state<MaybeValue>(
            [](Runtime& runtime, const char* start, string name, MaybeValue maybeValue, const char* end) -> MaybeValue {
                GEODE_UNWRAP_INTO(Value value, maybeValue);    
                return runtime.executeAssignment(name, value).map([]() { return std::monostate{}; }).mapErr([&](auto message) { return runtime.error(message, start, end).unwrapErr(); });
            }
        );
    };

}