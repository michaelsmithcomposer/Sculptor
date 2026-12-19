#pragma once
#include "lang/types.hpp"
#include "lang/grammar/identifier.hpp"

namespace sculptor::lang {

    struct name {
        static constexpr auto whitespace = dsl::ascii::space;
        static constexpr auto rule = dsl::whitespace(dsl::ascii::space) + dsl::opt(LEXY_LIT("#name") >> dsl::p<identifier>);    
        static constexpr auto value = lexy::callback<string>(
            [](std::string name)   { return name; },
            [](lexy::nullopt)      { return "Unnamed Material"; }
        );            
    };

    inline string scriptName(string_view source) {
        if (source.empty()) return "Unnamed Material";
        auto input = lexy::string_input(source.data(), source.data() + source.size());       
        auto parse = lexy::parse<name>(input, lexy::noop);
        if (parse) return parse.value();
        return "Unnamed Material";
    }   

}