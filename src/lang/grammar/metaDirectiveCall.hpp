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
            [](Runtime& runtime, const char* start, string name, vector<string> maybeIdArguments, RawArguments maybeArguments, const char* end) -> MaybeValue {
                if (!metaDirectives.contains(name)) return runtime.error(fmt::format("unknown directive: {}", name), start, end);
                MetaDirective directive = metaDirectives.at(name);               
                if (GEODE_UNWRAP_EITHER(idArguments, idArgumentsError, resolveIdArguments(name, maybeIdArguments, directive.idSignature))) {
                    Signature signature = directive.resolveSignature(idArguments);
                    if (GEODE_UNWRAP_EITHER(arguments, argumentsError, runtime.resolveArguments(name, maybeArguments, signature))) {
                        return asMaybeValue(directive.body(runtime, idArguments, arguments));
                    } else {
                        return Err(argumentsError);
                    }                     
                } else { 
                    return runtime.error(idArgumentsError, start, end);  
                }                                     
            }
        );
    };    

}