#include "lang/runtime/functions.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    void registerOperatorFunctions() {      
        
        fn({"negate", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(-value);
            }
            if (auto a = arguments.as<Point>()) {
                auto& [value] = *a;
                return Ok(-value);
            }
            return runtime.typeError("negate", arguments);
        }});

        fn({"add", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(l + r);
            }
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(l + r);
            }
            return runtime.typeError("add", arguments);
        }});

        fn({"subtract", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(l - r);
            }
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(l - r);
            }
            return runtime.typeError("subtract", arguments);
        }});

        fn({"multiply", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(l * r);
            }
            if (auto a = arguments.as<Point, float>()) {
                auto& [l, r] = *a;
                return Ok(l * r);
            }
            return runtime.typeError("multiply", arguments);
        }});

        fn({"divide", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return (r == 0.f) ? Ok(0.f) : Ok(l / r);
            }
            if (auto a = arguments.as<Point, float>()) {
                auto& [l, r] = *a;
                return (r == 0.f) ? Ok(Point{0, 0}) : Ok(l / r);
            }
            return runtime.typeError("divide", arguments);
        }});

        fn({"modulo", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(std::fmod(r + std::fmod(l, r), r));
            }            
            return runtime.typeError("modulo", arguments);
        }});

        fn({"pow", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(std::powf(l, r));
            }            
            return runtime.typeError("pow", arguments);
        }});   

        fn({"equals", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            Value l = arguments.get("lhs");
            Value r = arguments.get("rhs");
            if constexpr (std::is_same_v<std::decay_t<decltype(l)>, std::decay_t<decltype(r)>>) return Ok(l == r);
            else return Ok(false);            
            return runtime.typeError("equals", arguments);
        }});

        fn({"not_equals", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            Value l = arguments.get("lhs");
            Value r = arguments.get("rhs");
            if constexpr (std::is_same_v<std::decay_t<decltype(l)>, std::decay_t<decltype(r)>>) return Ok(l != r);
            else return Ok(true);            
            return runtime.typeError("not_equals", arguments);
        }});

        fn({"less", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(l < r);
            }
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(l.x < r.x && l.y < r.y);
            }
            return runtime.typeError("less", arguments);
        }});

        fn({"less_inclusive", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(l <= r);
            }
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(l.x <= r.x && l.y <= r.y);
            }
            return runtime.typeError("less_inclusive", arguments);
        }});

        fn({"greater", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(l > r);
            }
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(l.x > r.x && l.y > r.y);
            }
            return runtime.typeError("greater", arguments);
        }});

        fn({"greater_inclusive", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(l >= r);
            }
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(l.x >= r.x && l.y >= r.y);
            }
            return runtime.typeError("greater_inclusive", arguments);
        }});  

        fn({"not", {{"value", true}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<bool>()) {
                auto& [v] = *a;
                return Ok(!v);
            }            
            return runtime.typeError("not", arguments);
        }});

        fn({"and", {{"lhs", true}, {"rhs", true}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<bool, bool>()) {
                auto& [l, r] = *a;
                return Ok(l && r);
            }            
            return runtime.typeError("and", arguments);
        }});

        fn({"or", {{"lhs", true}, {"rhs", true}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<bool, bool>()) {
                auto& [l, r] = *a;
                return Ok(l || r);
            }            
            return runtime.typeError("or", arguments);
        }});
    }

}