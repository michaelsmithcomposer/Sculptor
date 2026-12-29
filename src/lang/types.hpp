#pragma once
#include <lexy/dsl.hpp>
#include <lexy/action/parse.hpp>
#include <lexy/callback.hpp>
#include "lib/utilities.hpp"
#include "lib/geometry.hpp"

namespace sculptor::lang {

    namespace dsl = lexy::dsl;

    struct List;
    using Point = CCPoint;
    struct ObjectId {
        int value = 1;
        bool operator==(const ObjectId&) const = default;
    };
    struct ColorChannel {
        int value = 1;
        bool operator==(const ColorChannel&) const = default;
    };
    struct Hsv {
        float h;
        float s;
        float v;
        bool absS = true;
        bool absV = true;
        bool operator==(const Hsv&) const = default;
    };   
    struct Color {
        float r;
        float g;
        float b;
        ccColor4F to4f();
        ccColor3B to3b() ;
        static Color from4f(ccColor4F c);
        static Color from3b(ccColor3B c);
        static Color from4b(ccColor4B c);
        Color toOklab();
        Color toRgb();
        Hsv toHsv() const;
        bool operator==(const Color&) const = default;
    };
    struct Transform {
        Point position;
        Point rotation;
        Point scale;
        bool flipX;
        bool flipY;
        bool operator==(const Transform&) const = default;
    };
    

    using Value = std::variant<std::monostate, float, bool, Point, Line, Triangle, Box, Transform, ObjectId, ColorChannel, Color, Hsv, List>;

    struct List {
        vector<Value> elements;
        bool operator==(const List&) const = default;
    };

    struct Identifier {
		string name;
		const char* start;
		const char* end;
	};

    // struct Field {
    //     string name;
    //     const char* start;
    //     const char* end;
    // };
   

    struct Input {
        string name;
        Value value;
        int leadingDigits;
        int trailingDigits;   
        size_t valueStart;
        size_t valueEnd;     
    };

    struct Error {        
        string message;
        size_t start;
        size_t end;
    };
    using Errors = vector<Error>;

    using MaybeValue = Result<Value, Errors>;
    using MaybeErrors = Result<void, Errors>;   

    struct Index {
        MaybeValue value;
        const char* start;
        const char* end;
    };

    struct ScriptParse {           
        vector<Input> inputs;   
        ObjectStates objects;
        vector<string> log;   
        size_t start;
        
        string formatLog() {        
            if (log.empty()) return "";        
            string result = log.front();
            for (int i = 1; i < log.size(); i++) {
                result.append(fmt::format("; {}", log[i]));
            }  
            return result;        
        }
    };
    using ScriptResult = Result<ScriptParse, Errors>;    

    template <typename T>
    string typeName() { return "none"; }
    template <> inline string typeName<float>() { return "float"; }
    template <> inline string typeName<bool>() { return "bool"; }
    template <> inline string typeName<Point>() { return "Point"; }
    template <> inline string typeName<Line>() { return "Line"; }
    template <> inline string typeName<Triangle>() { return "Triangle"; }
    template <> inline string typeName<Box>() { return "Box"; }
    template <> inline string typeName<Transform>() { return "Transform"; }
    template <> inline string typeName<ObjectId>() { return "ObjectId"; }
    template <> inline string typeName<ColorChannel>() { return "ColorChannel"; }
    template <> inline string typeName<Color>() { return "Color"; }
    template <> inline string typeName<Hsv>() { return "Hsv"; }
    template <> inline string typeName<List>() { return "List"; }

    string typeName(const Value& value);   

    Value defaultValue(const Value& value);
    
    std::string valueAsString(const Value& value); 

    string listAsString(const List& list);   

    Result<Value> mix(Value& a, Value& b, float t);    

    template <typename T> 
    Result<T> as(const Value& value) {
        if (std::holds_alternative<T>(value)) return Ok(std::get<T>(value));
        return Err("Expected {}, got {}", typeName<T>(), typeName(value));
    }
    template <typename T> 
    Result<T> as(const MaybeValue& value) {
        if (GEODE_UNWRAP_EITHER(v, _, value)) {
            if (std::holds_alternative<T>(v)) return Ok(std::get<T>(v));
            return Err("Expected {}, got {}", typeName<T>(), typeName(v));
        }    
        //TODO
        return Err("msg");        
    }

    template <typename T>
    MaybeValue asMaybeValue(Result<T, Errors> v) {
        return v.map([] { return std::monostate{}; });
    }

	template <typename T>
	concept ValueType = requires(T value) { Value{ value }; };

	template<ValueType T>
	inline MaybeValue listFromVector(vector<T> vec) {
		List result;		
		for (const auto& value : vec) {
			result.elements.emplace_back(value);
		}
		return Ok(result);
	}

    Result<Value> getValueField(const Value& value, const string& name);
    Result<> setValueField(Value& value, const string& name, const Value& fieldValue);
    Result<> setValueFields(Value& value, const std::span<Identifier>& fields, const Value& fieldValue);


}

// template <>
// struct fmt::formatter<sculptor::lang::List> {
// 	constexpr auto parse(fmt::format_parse_context& ctx) {
// 		return ctx.begin();
// 	}
// 	auto format(const sculptor::lang::List& list, fmt::format_context& ctx) const {
// 		fmt::format_to(ctx.out(), "List");
// 		return ctx.out();
// 	}
// };

// template <>
// struct fmt::formatter<sculptor::lang::Transform> {
// 	constexpr auto parse(fmt::format_parse_context& ctx) {
// 		return ctx.begin();
// 	}
// 	auto format(const sculptor::lang::Transform& transform, fmt::format_context& ctx) const {
// 		fmt::format_to(ctx.out(), "Transform [position: {}, rotation: {}, scale: {}, flipX: {}, flipY: {}]", transform.position, transform.rotation, transform.scale, transform.flipX, transform.flipY);
// 		return ctx.out();
// 	}
// };

// template <>
// struct fmt::formatter<sculptor::lang::ObjectId> {
// 	constexpr auto parse(fmt::format_parse_context& ctx) {
// 		return ctx.begin();
// 	}
// 	auto format(const sculptor::lang::ObjectId& objectId, fmt::format_context& ctx) const {
// 		fmt::format_to(ctx.out(), "ObjectId: {}", objectId.value);
// 		return ctx.out();
// 	}
// };

// template <>
// struct fmt::formatter<sculptor::lang::ColorChannel> {
// 	constexpr auto parse(fmt::format_parse_context& ctx) {
// 		return ctx.begin();
// 	}
// 	auto format(const sculptor::lang::ColorChannel& colorChannel, fmt::format_context& ctx) const {
// 		fmt::format_to(ctx.out(), "Color Channel: {}", colorChannel.value);
// 		return ctx.out();
// 	}
// };

// template <>
// struct fmt::formatter<sculptor::lang::Color> {
// 	constexpr auto parse(fmt::format_parse_context& ctx) {
// 		return ctx.begin();
// 	}
// 	auto format(const sculptor::lang::Color& color, fmt::format_context& ctx) const {
// 		fmt::format_to(ctx.out(), "Color [r: {}, g: {}, b: {}]", color.r, color.g, color.b);
// 		return ctx.out();
// 	}
// };

// template <>
// struct fmt::formatter<sculptor::lang::Hsv> {
// 	constexpr auto parse(fmt::format_parse_context& ctx) {
// 		return ctx.begin();
// 	}
// 	auto format(const sculptor::lang::Hsv& hsv, fmt::format_context& ctx) const {
// 		fmt::format_to(ctx.out(), "Hsv [hue: {}, saturation: {}, value: {}, absoluteSaturation: {}, absoluteValue: {}]", hsv.h, hsv.s, hsv.v, hsv.absS, hsv.absV);
// 		return ctx.out();
// 	}
// };

template <>
struct fmt::formatter<sculptor::lang::Value> {
	constexpr auto parse(fmt::format_parse_context& ctx) {
		return ctx.begin();
	}
	auto format(const sculptor::lang::Value& value, fmt::format_context& ctx) const {
		return std::visit([&](const auto& v) { return fmt::format_to(ctx.out(), "{}", valueAsString(v)); }, value);
	}
};