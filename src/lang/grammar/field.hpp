#pragma once
#include "lang/types.hpp"
#include "lang/grammar/identifier.hpp"

namespace sculptor::lang {

    struct Field {
        string name;
        const char* start;
        const char* end;
    };

    struct field_list {
        static constexpr auto rule = dsl::list(dsl::lit_c<'.'> >> (dsl::position + dsl::p<identifier> + dsl::position));
        static constexpr auto value = lexy::fold_inplace<vector<Field>>({},
            [](vector<Field>& fields, const char* start, string name, const char* end) {
                fields.push_back(Field{name, start, end});
            }
        );
    };    

    inline MaybeValue accessField(Value value, Field field) {
        return std::visit(
            overloaded {
                [&](Point value) -> MaybeValue {
                    if (field.name == "x") return Ok(static_cast<float>(value.x));
                    if (field.name == "y") return Ok(static_cast<float>(value.y));
                    return Err(Errors{{fmt::format("{} has no field {}", typeOf(value), field.name), field.start, field.end}});
                },
                [&](Line value) -> MaybeValue {
                    if (field.name == "a") return Ok(value.a);
                    if (field.name == "b") return Ok(value.b);
                    return Err(Errors{{fmt::format("{} has no field {}", typeOf(value), field.name), field.start, field.end}});
                },
                [&](Triangle value) -> MaybeValue {
                    if (field.name == "a") return Ok(value.a);
                    if (field.name == "b") return Ok(value.b);
                    if (field.name == "c") return Ok(value.c);
                    return Err(Errors{{fmt::format("{} has no field {}", typeOf(value), field.name), field.start, field.end}});
                },
                [&](Box value) -> MaybeValue {
                    if (field.name == "a") return Ok(value.a);
                    if (field.name == "b") return Ok(value.b);
                    if (field.name == "width") return Ok(value.width);					
                    return Err(Errors{{fmt::format("{} has no field {}", typeOf(value), field.name), field.start, field.end}});
                },
                [&](Transform value) -> MaybeValue {
                    if (field.name == "position") return Ok(value.position);
                    if (field.name == "rotation") return Ok(value.rotation);
                    if (field.name == "scale") return Ok(value.scale); 
                    if (field.name == "flipX") return Ok(value.flipX);
                    if (field.name == "flipY") return Ok(value.flipY);
                    return Err(Errors{{fmt::format("{} has no field {}", typeOf(value), field.name), field.start, field.end}});
                },
                [&](auto) -> MaybeValue {
                    return Err(Errors{{fmt::format("{} has no field {}", typeOf(value), field.name), field.start, field.end}});
                }
            },
            value
        );
    }

    inline MaybeValue accessFieldList(MaybeValue value, vector<Field> fields) {
		GEODE_UNWRAP_INTO(Value v, value);
		for (auto field : fields) {			
			GEODE_UNWRAP_INTO(v, accessField(v, field));
		}
		return Ok(v);
	}

}