#pragma once
#include "lang/types.hpp"
#include "lang/grammar/block.hpp"


namespace sculptor::lang {

    struct script {
        static constexpr auto whitespace = dsl::ascii::space;
        static constexpr auto rule = dsl::p<name> + dsl::p<block>;
        static constexpr auto value = lexy::callback<MaybeErrors>(
            [](string, MaybeErrors result) -> MaybeErrors {
                return result;
            }
        );
    };

}