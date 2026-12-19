#pragma once
#include <lexy/dsl.hpp>
#include <lexy/action/parse.hpp>
#include <lexy/callback.hpp>
#include "lib/utilities.hpp"
#include "lib/geometry.hpp"

namespace sculptor::lang {

    namespace dsl = lexy::dsl;

    using Point = CCPoint;

    struct Transform {
        Point position;
        Point rotation;
        Point scale;
        bool flipX;
        bool flipY;
        bool operator==(const Transform&) const = default;
    };

    struct HSV {
        float hue;
        float saturation;
        float value;
        bool absoluteSaturation;
        bool absoluteValue;
        bool operator==(const HSV&) const = default;
    };

    struct List;

    using Value = std::variant<float, bool, Point, Line, Triangle, Box, Transform, HSV, List, std::monostate>;

    struct List {
        vector<Value> elements;
        bool operator==(const List&) const = default;
    };

    struct Error {        
        string message;
        size_t start;
        size_t end;
    };
    using Errors = vector<Error>;

    using MaybeValue = Result<Value, Errors>;
    using MaybeErrors = Result<void, Errors>;

   

    struct ScriptParse {              
        ObjectStates objects;
        vector<string> log;   
        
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
    template <> inline string typeName<HSV>() { return "HSV"; }
    template <> inline string typeName<List>() { return "List"; }

    inline string typeName(const Value& value) {
        return std::visit(
            overloaded{
                [](float _)     { return typeName<float>(); },
                [](bool _)      { return typeName<bool>(); },
                [](Point _)     { return typeName<Point>(); },
                [](Line _)      { return typeName<Line>(); },
                [](Triangle _)  { return typeName<Triangle>(); },                
                [](Box _)       { return typeName<Box>(); },
                [](Transform _) { return typeName<Transform>(); },
                [](HSV _)       { return typeName<HSV>(); },
                [](List _)      { return typeName<List>(); },
                [](auto)        { return typeName<std::monostate>(); },
            }, 
            value
        );
    }   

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

}

template <>
struct fmt::formatter<sculptor::lang::List> {
	constexpr auto parse(fmt::format_parse_context& ctx) {
		return ctx.begin();
	}
	auto format(const sculptor::lang::List& list, fmt::format_context& ctx) const {
		fmt::format_to(ctx.out(), "List");
		return ctx.out();
	}
};

template <>
struct fmt::formatter<sculptor::lang::Transform> {
	constexpr auto parse(fmt::format_parse_context& ctx) {
		return ctx.begin();
	}
	auto format(const sculptor::lang::Transform& transform, fmt::format_context& ctx) const {
		fmt::format_to(ctx.out(), "Transform [position: {}, rotation: {}, scale: {}, flipX: {}, flipY: {}]", transform.position, transform.rotation, transform.scale, transform.flipX, transform.flipY);
		return ctx.out();
	}
};

template <>
struct fmt::formatter<sculptor::lang::HSV> {
	constexpr auto parse(fmt::format_parse_context& ctx) {
		return ctx.begin();
	}
	auto format(const sculptor::lang::HSV& hsv, fmt::format_context& ctx) const {
		fmt::format_to(ctx.out(), "HSV [hue: {}, saturation: {}, value: {}, absoluteSaturation: {}, absoluteValue: {}]", hsv.hue, hsv.saturation, hsv.value, hsv.absoluteSaturation, hsv.absoluteValue);
		return ctx.out();
	}
};

template <>
struct fmt::formatter<sculptor::lang::Value> {
	constexpr auto parse(fmt::format_parse_context& ctx) {
		return ctx.begin();
	}
	auto format(const sculptor::lang::Value& value, fmt::format_context& ctx) const {
		return std::visit([&](const auto& v) { return fmt::format_to(ctx.out(), "{}", v); }, value);
	}
};