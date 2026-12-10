#pragma once
#include "lang/types.hpp"
#include "lang/argument.hpp"
#include "lang/grammar/functionCall.hpp"
#include "lang/runtime/metaDirectives.hpp"

namespace sculptor::lang {

    struct curly_bracketed_argument_list {
		static constexpr auto rule = dsl::curly_bracketed.opt_list(dsl::p<argument>, dsl::sep(dsl::comma));
		static constexpr auto value = lexy::as_list<RawArguments>;
	};

    struct meta_directive_call {
        static constexpr auto rule = [] {
			return dsl::peek(dsl::lit_c<'#'>) >> (
                dsl::position 
                + dsl::lit_c<'#'> 
                + dsl::p<identifier> 
                + dsl::p<identifier_list> 
                + dsl::p<curly_bracketed_argument_list>
                + dsl::position
            );
		}();
        static constexpr auto value = lexy::callback_with_state<MaybeValue>(
            [](Runtime& runtime, const char* start, string name, vector<string> idArguments, RawArguments arguments, const char* end) -> MaybeValue {
                if (metaDirectives.contains(name)) return Err(Errors{{ fmt::format("unknown directive {}", name), start, end }});
                MetaDirective directive = metaDirectives.at(name);

                Result<IdArguments> r = resolveIdArguments(name, idArguments, directive.idSignature);
                if (r.isErr()) return Err(Errors{{ r.unwrapErr(), start, end }});

                Signature signature = directive.resolveSignature(r.unwrap());
                Result<Arguments, Errors> e = resolveArguments(name, arguments, signature);
                if (e.isErr()) return asMaybeValue(e);
                
                return asMaybeValue(directive.body(runtime, e.unwrap()));                
            }
        );
    };    

}