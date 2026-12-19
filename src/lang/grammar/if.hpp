#pragma once
#include "lang/types.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    struct expression;
	struct block_source;

    struct if_statement {
        static constexpr auto rule = dsl::peek(LEXY_LIT("if")) >> (
            dsl::position 
            + LEXY_LIT("if") 
            + dsl::recurse<expression> 
            + dsl::recurse<block_source> + 
            (dsl::opt(LEXY_LIT("else") >> dsl::recurse<block_source>))
            + dsl::position            
        );
        static constexpr auto value = lexy::callback_with_state<MaybeValue>(
            [](Runtime& runtime, const char* start, MaybeValue maybePredicate, string_view source, lexy::nullopt, const char* end) -> MaybeValue {
                GEODE_UNWRAP_INTO(bool predicate, as<bool>(maybePredicate).mapErr([&](auto) { return runtime.error("if predicate must be bool", start, end).unwrapErr(); }));
                return asMaybeValue(runtime.executeIfStatement(source, nullopt, predicate));
            },
            [](Runtime& runtime, const char* start, MaybeValue maybePredicate, string_view ifSource, string_view elseSource, const char* end) -> MaybeValue {
                GEODE_UNWRAP_INTO(bool predicate, as<bool>(maybePredicate).mapErr([&](auto) { return runtime.error("if predicate must be bool", start, end).unwrapErr(); }));
                return asMaybeValue(runtime.executeIfStatement(ifSource, elseSource, predicate));
            }
        );

    }; 

}