#pragma once
#include "lang/types.hpp"
#include "lang/argument.hpp"
#include "lang/grammar/functionCall.hpp"
#include "lang/runtime/annotations.hpp"

namespace sculptor::lang {

    struct curly_bracketed_argument_list {
		static constexpr auto rule = dsl::curly_bracketed.opt_list(dsl::p<argument>, dsl::sep(dsl::comma));
		static constexpr auto value = lexy::as_list<RawArguments>;
	};

    struct annotation_call {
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
            [](Runtime& runtime, const char* start, Identifier id, vector<Identifier> maybeIdArguments, RawArguments maybeArguments, const char* end) -> MaybeValue {                
                if (!annotations.contains(id.name)) return runtime.error(fmt::format("unknown annotation: {}", id.name), start, end);
                Annotation annotation = annotations.at(id.name);               
                if (GEODE_UNWRAP_EITHER(idArguments, idArgumentsError, resolveIdArguments(id.name, maybeIdArguments, annotation.idSignature))) {
                    Signature signature = annotation.resolveSignature(idArguments);
                    if (GEODE_UNWRAP_EITHER(arguments, argumentsError, runtime.resolveArguments(id.name, maybeArguments, signature))) {
                        return asMaybeValue(annotation.body(runtime, idArguments, arguments));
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