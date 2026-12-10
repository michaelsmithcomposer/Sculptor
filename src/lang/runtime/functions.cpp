#include "functions.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    void registerFunctions() {
        registerFunction({"negate", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(-value);
            }
            if (auto a = arguments.as<Point>()) {
                auto& [value] = *a;
                return Ok(-value);
            }
            return Err(arguments.error("negate"));
        }});
        registerFunction({"add", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(l + r);
            }
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(l + r);
            }
            return Err(arguments.error("add"));
        }});
        registerFunction({"subtract", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(l - r);
            }
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(l - r);
            }
            return Err(arguments.error("subtract"));
        }});
        registerFunction({"multiply", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(l * r);
            }
            if (auto a = arguments.as<Point, float>()) {
                auto& [l, r] = *a;
                return Ok(l * r);
            }
            return Err(arguments.error("multiply"));
        }});
        registerFunction({"divide", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return (r == 0.f) ? Ok(0.f) : Ok(l / r);
            }
            if (auto a = arguments.as<Point, float>()) {
                auto& [l, r] = *a;
                return (r == 0.f) ? Ok(Point{0, 0}) : Ok(l / r);
            }
            return Err(arguments.error("divide"));
        }});
        //
        registerFunction({"equals", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            Value l = arguments.get("lhs");
            Value r = arguments.get("rhs");
            if constexpr (std::is_same_v<std::decay_t<decltype(l)>, std::decay_t<decltype(r)>>) return Ok(l == r);
            else return Ok(false);            
            return Err(arguments.error("equals"));
        }});
        registerFunction({"not_equals", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            Value l = arguments.get("lhs");
            Value r = arguments.get("rhs");
            if constexpr (std::is_same_v<std::decay_t<decltype(l)>, std::decay_t<decltype(r)>>) return Ok(l != r);
            else return Ok(true);            
            return Err(arguments.error("equals"));
        }});
        registerFunction({"less", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(l < r);
            }
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(l.x < r.x && l.y < r.y);
            }
            return Err(arguments.error("less"));
        }});
        registerFunction({"less_inclusive", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(l <= r);
            }
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(l.x <= r.x && l.y <= r.y);
            }
            return Err(arguments.error("less_inclusive"));
        }});
        registerFunction({"greater", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(l > r);
            }
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(l.x > r.x && l.y > r.y);
            }
            return Err(arguments.error("greater"));
        }});
        registerFunction({"greater_inclusive", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(l >= r);
            }
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(l.x >= r.x && l.y >= r.y);
            }
            return Err(arguments.error("greater_inclusive"));
        }});
        //
        registerFunction({"not", {{"value", true}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<bool>()) {
                auto& [v] = *a;
                return Ok(!v);
            }            
            return Err(arguments.error("not"));
        }});
        registerFunction({"and", {{"lhs", true}, {"rhs", true}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<bool, bool>()) {
                auto& [l, r] = *a;
                return Ok(l && r);
            }            
            return Err(arguments.error("and"));
        }});
        registerFunction({"or", {{"lhs", true}, {"rhs", true}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<bool, bool>()) {
                auto& [l, r] = *a;
                return Ok(l || r);
            }            
            return Err(arguments.error("or"));
        }});
        //
        registerFunction({"point", {{"x", 0.f}, {"y", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [x, y] = *a;
                return Ok(Point{x, y});
            }            
            return Err(arguments.error("point"));
        }});
        registerFunction({"line", {{"a", Point{0, 0}}, {"b", Point{0, 0}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Point, Point>()) {
                auto& [a, b] = *args;
                return Ok(Line{a, b});
            }            
            return Err(arguments.error("line"));
        }});
        registerFunction({"triangle", {{"a", Point{0, 0}}, {"b", Point{0, 0}}, {"c", Point{0, 0}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Point, Point, Point>()) {
                auto& [a, b, c] = *args;
                return Ok(Triangle{a, b, c});
            }            
            return Err(arguments.error("triangle"));
        }});
        registerFunction({"box", {{"a", Point{0, 0}}, {"b", Point{0, 0}}, {"width", 1.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Point, Point, float>()) {
                auto& [a, b, width] = *args;
                return Ok(Box{a, b, width});
            }            
            return Err(arguments.error("box"));
        }});
        registerFunction({"transform", {{"position", Point{0, 0}}, {"rotation", Point{0, 0}}, {"scale", Point{1, 1}}, {"flipX", false}, {"flipY", false}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Point, Point, Point, bool, bool>()) {
                auto& [position, rotation, scale, flipX, flipY] = *args;
                return Ok(Transform{position, rotation, scale, flipX, flipY});
            }            
            return Err(arguments.error("transform"));
        }});
        //
        registerFunction({"get", {{"list", List{{0.f}}}, {"index", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<List, float>()) {
                auto& [list, index] = *args;
                int i = static_cast<int>(index);
                if (i >= list.elements.size()) return Err(Errors{{ fmt::format("list index out of bounds: {}", i), arguments.arguments[1].start, arguments.arguments[1].end }});
                return Ok(list.elements.at(i));
            }            
            return Err(arguments.error("get"));
        }});
        //
        registerFunction({"log", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            Value value = arguments.arguments[0].value;
            runtime.log.push_back(fmt::format("{}", value));
            return Ok(std::monostate{});
        }});

    }

}