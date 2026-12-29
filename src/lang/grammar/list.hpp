#pragma once
#include "lang/types.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {   	

    struct expression;

	struct list_literal {
		static constexpr auto rule = [] {
			return dsl::peek(dsl::lit_c<'['>) >> dsl::square_bracketed(dsl::list(dsl::recurse<expression>, dsl::sep(dsl::comma)));
		}();
		static constexpr auto value = lexy::as_list<std::vector<MaybeValue>> >> lexy::callback<MaybeValue>(
			[](vector<MaybeValue> maybeValues) -> MaybeValue {
				List list;
				for (const auto& maybeValue : maybeValues) {
					GEODE_UNWRAP_INTO(Value value, maybeValue);
					list.elements.push_back(value);
				}
				return Ok(list);
			}
		);
	};

    struct index_list {
        static constexpr auto rule = dsl::list(dsl::peek(dsl::lit_c<'['>) >> dsl::square_bracketed(dsl::position + dsl::recurse<expression> + dsl::position));
        static constexpr auto value = lexy::fold_inplace<vector<Index>>({},
            [](vector<Index>& indices, const char* start, MaybeValue value, const char* end) {
                indices.push_back(Index{value, start, end});
            }
        );
    }; 



}