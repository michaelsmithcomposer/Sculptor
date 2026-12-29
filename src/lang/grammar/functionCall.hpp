#pragma once
#include "lang/types.hpp"
#include "lang/argument.hpp"
#include "lang/grammar/identifier.hpp"
#include "lang/runtime/runtime.hpp"
#include "lang/runtime/functions.hpp"

namespace sculptor::lang {

    struct expression;

    struct argument {
        static constexpr auto rule = [] {
			auto named = dsl::peek(id + dsl::lit_c<':'>) >> (dsl::position + dsl::p<identifier> + dsl::lit_c<':'> + dsl::recurse<expression> + dsl::position);
			auto positional = dsl::else_ >> (dsl::position + dsl::recurse<expression> + dsl::position);
			return named | positional;
		}();
        static constexpr auto value = lexy::callback<RawArgument>(
			[](const char* start, MaybeValue value, const char* end) { return RawArgument{ nullopt, value, start, end }; },
			[](const char* start, Identifier id, MaybeValue value, const char* end) { return RawArgument{ id.name, value, start, end }; }
		);
    };
    struct argument_list {
		static constexpr auto rule = dsl::parenthesized.opt_list(dsl::p<argument>, dsl::sep(dsl::comma));
		static constexpr auto value = lexy::as_list<RawArguments>;
	};

    struct function_call {
        static constexpr auto rule = [] {
			return dsl::peek(id + dsl::lit_c<'('>) >> (dsl::position + dsl::p<identifier> + dsl::p<argument_list> + dsl::position);
		}();
        static constexpr auto value = lexy::callback_with_state<MaybeValue>(
            [](Runtime& runtime, const char* start, Identifier id, RawArguments arguments, const char* end) -> MaybeValue {
                if (!functions.contains(id.name)) return runtime.error(fmt::format("unknown function: {}", id.name), start, end);
                Function function = functions.at(id.name);

                Result<Arguments, Errors> r = runtime.resolveArguments(id.name, arguments, function.signature);
                if (r.isErr()) return asMaybeValue(r);
                
                return function.body(runtime, r.unwrap());
            }
        );

    };    

}