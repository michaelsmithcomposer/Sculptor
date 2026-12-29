#pragma once
#include "lang/types.hpp"

namespace sculptor::lang {

    constexpr auto id = dsl::identifier(dsl::ascii::alpha, dsl::ascii::alpha_digit_underscore);



	struct identifier {
		static constexpr auto rule = id;
		static constexpr auto value = lexy::callback<Identifier>(
			[](auto lex) -> Identifier {
				return {string(lex.begin(), lex.end()), lex.begin(), lex.end()};
			}
		);
	};

	struct identifier_list {
		static constexpr auto rule = dsl::opt(dsl::list(dsl::p<identifier>));
		static constexpr auto value = lexy::as_list<vector<Identifier>>;
	};

}