#pragma once
#include "lang/types.hpp"
#include "lang/grammar/identifier.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    struct expression;

    struct field_list {
        static constexpr auto rule = dsl::list(dsl::lit_c<'.'> >> (dsl::p<identifier>));
        static constexpr auto value = lexy::fold_inplace<vector<Identifier>>({},
            [](vector<Identifier>& fields, Identifier id) {
                fields.push_back(id);
            }
        );
    };    
    
    struct field_assignment {
        static constexpr auto rule = [] {
            return dsl::peek(id + dsl::p<field_list> + dsl::whitespace(dsl::ascii::space) + dsl::lit_c<'='>) >> (dsl::position + dsl::p<identifier> + dsl::p<field_list> + dsl::lit_c<'='> + dsl::recurse<expression> + dsl::position);
        }();
        static constexpr auto value = lexy::callback_with_state<MaybeValue>(
            [](Runtime& runtime, const char* start, Identifier id, vector<Identifier> fields, MaybeValue maybeValue, const char* end) -> MaybeValue {
                GEODE_UNWRAP_INTO(Value value, maybeValue);    
                return runtime.doFieldAssignment(id, fields, value);
            }
        );
    };



}