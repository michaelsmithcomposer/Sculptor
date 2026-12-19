#pragma once
#include "lang/types.hpp"
#include "lang/grammar/identifier.hpp"

namespace sculptor::lang {

    struct Field {
        string name;
        const char* start;
        const char* end;
    };

    struct field_list {
        static constexpr auto rule = dsl::list(dsl::lit_c<'.'> >> (dsl::position + dsl::p<identifier> + dsl::position));
        static constexpr auto value = lexy::fold_inplace<vector<Field>>({},
            [](vector<Field>& fields, const char* start, string name, const char* end) {
                fields.push_back(Field{name, start, end});
            }
        );
    };        



}