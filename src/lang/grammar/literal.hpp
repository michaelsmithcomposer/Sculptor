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
				return numFromString<float>(str).mapErr([&](auto) { return Errors{{ fmt::format("bad float literal: {}", str), 0, 0 }}; });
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

}