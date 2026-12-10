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

    struct List;

    using Value = std::variant<float, bool, Point, Line, Triangle, Box, Transform, List, std::monostate>;

    struct List {
        vector<Value> elements;
        bool operator==(const List&) const = default;
    };

    struct Error {        
        string message;
        const char* start;
        const char* end;

        std::pair<size_t, size_t> indices(string_view source) const {
            return { size_t(start - source.data()), size_t(end - source.data()) };
        }
        string getMessage() const {
            return fmt::format("{}", message);
        }
        string getMessageWithPosition() const {
            return fmt::format("(...) Error: {}", message);
        }
    };
    using Errors = vector<Error>;

    using MaybeValue = Result<Value, Errors>;
    using MaybeErrors = Result<void, Errors>;

    

    template <typename T>
    string typeOf() { return "none"; }
    template <> inline string typeOf<float>() { return "float"; }
    template <> inline string typeOf<bool>() { return "bool"; }
    template <> inline string typeOf<Point>() { return "Point"; }
    template <> inline string typeOf<Line>() { return "Line"; }
    template <> inline string typeOf<Triangle>() { return "Triangle"; }
    template <> inline string typeOf<Box>() { return "Box"; }
    template <> inline string typeOf<Transform>() { return "Transform"; }
    template <> inline string typeOf<List>() { return "List"; }

    inline string typeOf(const Value& value) {
        return std::visit(
            overloaded{
                [](float _)     { return typeOf<float>(); },
                [](bool _)      { return typeOf<bool>(); },
                [](Point _)     { return typeOf<Point>(); },
                [](Line _)      { return typeOf<Line>(); },
                [](Triangle _)  { return typeOf<Triangle>(); },                
                [](Box _)       { return typeOf<Box>(); },
                [](Transform _) { return typeOf<Transform>(); },
                [](List _)      { return typeOf<List>(); },
                [](auto)        { return typeOf<std::monostate>(); },
            }, 
            value
        );
    }   

    template <typename T> 
    Result<T> as(const Value& value) {
        if (std::holds_alternative<T>(value)) return Ok(std::get<T>(value));
        return Err("Expected {}, got {}", typeOf<T>(), typeOf(value));
    }
    template <typename T>
    Result<T, Errors> as(MaybeValue value, const char* start, const char* end) {
        GEODE_UNWRAP_INTO(Value v, value);
        return as<T>(v).mapErr([&](string message) { return Errors {{ message, start, end }}; });
    }

    inline MaybeValue asMaybeValue(Result<> v, const char* start, const char* end) {
        return v.map([] { return std::monostate{}; }).mapErr([&](string message) { return Errors{{message, start, end}}; });
    }

    template <typename T>
    MaybeValue asMaybeValue(Result<T, Errors> v) {
        return v.map([] { return std::monostate{}; });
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
struct fmt::formatter<sculptor::lang::Value> {
	constexpr auto parse(fmt::format_parse_context& ctx) {
		return ctx.begin();
	}
	auto format(const sculptor::lang::Value& value, fmt::format_context& ctx) const {
		return std::visit([&](const auto& v) { return fmt::format_to(ctx.out(), "{}", v); }, value);
	}
};