#pragma once
#include "lang/types.hpp"

namespace sculptor::lang {   

	struct float_literal : lexy::token_production {
		static constexpr auto rule = [] {
			auto integer = dsl::digits<>;
			auto fractional = dsl::peek(dsl::lit_c<'.'> + dsl::ascii::digit) >> (dsl::lit_c<'.'> + dsl::digits<>);
			return dsl::capture(dsl::token(integer + dsl::opt(fractional)));
        }();
		static constexpr auto value = lexy::callback<MaybeValue>(
			[](auto lex) -> MaybeValue {
				string str(lex.begin(), lex.end());
				return numFromString<float>(str).mapErr([&](auto) { return Errors{{ fmt::format("bad float literal: {}", str), lex.begin(), lex.end() }}; });
			}
		);
	};

	struct bool_literal : lexy::token_production {
		static constexpr auto rule = [] {
			return dsl::capture(dsl::token(LEXY_LIT("true") | LEXY_LIT("false")));
        }();
		static constexpr auto value = lexy::callback<MaybeValue>(
			[](auto lex) -> MaybeValue {
				return Ok(string_view(lex.begin(), lex.end()) == "true");
			}
		);
	};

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

}