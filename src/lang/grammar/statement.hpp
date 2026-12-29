#pragma once
#include "lang/types.hpp"
#include "lang/grammar/variable.hpp"
#include "lang/grammar/field.hpp"
#include "lang/grammar/if.hpp"
#include "lang/grammar/for.hpp"
#include "lang/grammar/functionCall.hpp"
#include "lang/grammar/annotationCall.hpp"

namespace sculptor::lang {

    struct statement{
        static constexpr auto rule = [] {
            return dsl::p<variable_assignment> 
            | dsl::p<field_assignment>
            | dsl::p<if_statement> 
            | dsl::p<for_statement> 
            | dsl::p<function_call> 
            | dsl::p<annotation_call>;
        }();
        static constexpr auto value = lexy::forward<MaybeValue>;
    };

}