#pragma once
#include "lang/types.hpp"
#include "lang/grammar/statement.hpp"

namespace sculptor::lang {

    struct block {
        static constexpr auto whitespace = dsl::ascii::space;
        static constexpr auto rule = dsl::list(dsl::p<statement>) + dsl::eof;;
        static constexpr auto value = lexy::fold_inplace<Errors>({}, 
            [](Errors& errors, MaybeValue result) {
                if (result.isErr()) errors.append_range(result.unwrapErr());
            }
        ) >> lexy::callback<MaybeErrors>(
            [](Errors errors) -> MaybeErrors {
                if (errors.empty()) return Ok();
                return Err(errors); 
            }
        );
    };

    struct block_source {
        struct braces {};
        static constexpr auto rule = dsl::curly_bracketed(
			dsl::position +
			dsl::context_counter<braces>.create<0>() +
			dsl::loop(
				dsl::peek(dsl::lit_c<'}'>) >> (dsl::context_counter<braces>.is_zero() >> dsl::break_ | dsl::lit_c<'}'> >> dsl::context_counter<braces>.dec())
				| dsl::lit_c<'{'> >> dsl::context_counter<braces>.inc()
				| dsl::ascii::character
			)
			+ dsl::position
		);
        static constexpr auto value = lexy::callback<string_view>(
			[](const char* start, const char* end) {
				return string_view(start, end - start);
			}
		);
    };

}