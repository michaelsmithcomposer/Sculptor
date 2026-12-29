#pragma once
#include "lang/types.hpp"
#include "lang/grammar/identifier.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    struct expression;
	struct block_source;

    struct for_statement {
        static constexpr auto rule = dsl::peek(LEXY_LIT("for")) >> ( 
            dsl::position 
            + LEXY_LIT("for") 
            + dsl::p<identifier> 
            + dsl::opt(dsl::lit_c<','> >> dsl::p<identifier>) 
            + LEXY_LIT("in") 
            + dsl::recurse<expression> 
            + dsl::recurse<block_source>
            + dsl::position
        );
        static constexpr auto value = lexy::callback_with_state<MaybeValue>(
            [](Runtime& runtime, const char* start, Identifier id, lexy::nullopt, MaybeValue maybeList, string_view source, const char* end) -> MaybeValue {
                // TODO: error name
                GEODE_UNWRAP_INTO(List list, as<List>(maybeList).mapErr([&](auto) { return runtime.error("list error", start, end).unwrapErr(); }));
                return asMaybeValue(runtime.doForStatement(source, id.name, nullopt, list));
            },
            [](Runtime& runtime, const char* start, Identifier id, Identifier indexId, MaybeValue maybeList, string_view source, const char* end) -> MaybeValue {
                GEODE_UNWRAP_INTO(List list, as<List>(maybeList).mapErr([&](auto) { return runtime.error("list error", start, end).unwrapErr(); }));
                return asMaybeValue(runtime.doForStatement(source, id.name, indexId.name, list));
            }
        );

    };

}