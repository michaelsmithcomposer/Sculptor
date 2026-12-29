#include "lang/runtime/functions.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    void registerMathFunctions() { 
        
        fn({"abs", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(abs(value));
            }
            if (auto a = arguments.as<Point>()) {
                auto& [value] = *a;
                return Ok(Point{abs(value.x), abs(value.y)});
            }
            return runtime.typeError("abs", arguments);
        }});

        fn({"ceil", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(ceil(value));
            }
            if (auto a = arguments.as<Point>()) {
                auto& [value] = *a;
                return Ok(Point{ceil(value.x), ceil(value.y)});
            }
            return runtime.typeError("ceil", arguments);
        }});

        fn({"clamp", {{"value", 0.f}, {"min", 0.f}, {"max", 1.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float, float>()) {
                auto& [value, min, max] = *a;
                return Ok(clamp(value, min, max));
            }
            if (auto a = arguments.as<Point, float, float>()) {
                auto& [value, min, max] = *a;
                return Ok(Point{clamp(value.x, min, max), clamp(value.y, min, max)});
            }
            return runtime.typeError("clamp", arguments);
        }});

        fn({"exp", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(exp(value));
            }            
            return runtime.typeError("exp", arguments);
        }});       

        fn({"floor", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(floor(value));
            }
            if (auto a = arguments.as<Point>()) {
                auto& [value] = *a;
                return Ok(Point{floor(value.x), floor(value.y)});
            }
            return runtime.typeError("floor", arguments);
        }});

        fn({"fract", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(value - floor(value));
            }
            if (auto a = arguments.as<Point>()) {
                auto& [value] = *a;
                return Ok(Point{value.x - floor(value.x), value.y - floor(value.y)});
            }
            return runtime.typeError("fract", arguments);
        }});

        fn({"inv_mix", {{"min", 0.f}, {"max", 1.f}, {"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float, float>()) {
                auto& [min, max, value] = *a;
                return Ok(inverseLerp(min, max, value));
            }
            if (auto a = arguments.as<Point, Point, Point>()) {
                auto& [min, max, value] = *a;
                return Ok(Point{inverseLerp(min.x, max.x, value.x), inverseLerp(min.y, max.y, value.y)});
            }
            return runtime.typeError("inv_mix", arguments);
        }});

        fn({"log", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(std::log(value));
            }            
            return runtime.typeError("log", arguments);
        }});

        fn({"inv_mix", {{"value", 0.f}, {"inMin", 0.f}, {"inMax", 1.f}, {"outMin", 0.f}, {"outMax", 1.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float, float, float, float>()) {
                auto& [value, inMin, inMax, outMin, outMax] = *a;
                return Ok(linearMap(value, inMin, inMax, outMin, outMax));
            }
            if (auto a = arguments.as<Point, Point, Point, Point, Point>()) {
                auto& [value, inMin, inMax, outMin, outMax] = *a;
                return Ok(Point{linearMap(value.x, inMin.x, inMax.x, outMin.x, outMax.x), linearMap(value.y, inMin.y, inMax.y, outMin.y, outMax.y)});
            }
            return runtime.typeError("inv_mix", arguments);
        }});

        fn({"max", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(std::max(l, r));
            }     
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(Point{std::max(l.x, r.x), std::max(l.y, r.y)});
            }          
            return runtime.typeError("max", arguments);
        }});

        fn({"min", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(std::min(l, r));
            }     
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(Point{std::min(l.x, r.x), std::min(l.y, r.y)});
            }          
            return runtime.typeError("min", arguments);
        }});

        fn({"mix", {{"lhs", 0.f}, {"rhs", 0.f}, {"t", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (GEODE_UNWRAP_EITHER(t, _, as<float>(arguments.get("t")))) {
                Value l = arguments.get("lhs");
                Value r = arguments.get("rhs");
                return mix(l, r, t).mapErr([&](auto) { return runtime.typeError("mix", arguments).unwrapErr(); });
            } else {
                return runtime.typeError("mix", arguments);
            }                       
        }});

        fn({"noise", {}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            return Ok(noiseIndex(runtime.seed++));
        }});

        fn({"polar", {{"radius", 0.f}, {"angle", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [radius, angle] = *a;
                return Ok(fromPolar(radius, CC_DEGREES_TO_RADIANS(angle)));
            }
            return runtime.typeError("polar", arguments);
        }});   

        fn({"round", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(round(value));
            }
            if (auto a = arguments.as<Point>()) {
                auto& [value] = *a;
                return Ok(Point{round(value.x), round(value.y)});
            }
            return runtime.typeError("round", arguments);
        }});

        fn({"sign", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(sign(value));
            }
            if (auto a = arguments.as<Point>()) {
                auto& [value] = *a;
                return Ok(Point{sign(value.x), sign(value.y)});
            }
            return runtime.typeError("sign", arguments);
        }});

        fn({"smoothstep", {{"min", 0.f}, {"max", 0.f}, {"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float, float>()) {
                auto& [min, max, value] = *a;
                float t = clamp(inverseLerp(min, max, value), 0, 1);
                return Ok(t * t * (3 - 2 * t));
            }
            return runtime.typeError("smoothstep", arguments);
        }});
        
        fn({"sqrt", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(sqrtf(value));
            }
            return runtime.typeError("sqrt", arguments);
        }});

        fn({"step", {{"edge", 0.f}, {"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [edge, value] = *a;
                return Ok(value < edge ? 0.f : 1.f);
            }
            return runtime.typeError("step", arguments);
        }});

        fn({"wrap", {{"value", 0.f}, {"min", 0.f}, {"max", 1.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float, float>()) {
                auto& [value, min, max] = *a;
                return Ok(wrap(value, min, max));
            }
            if (auto a = arguments.as<Point, float, float>()) {
                auto& [value, min, max] = *a;
                return Ok(Point{wrap(value.x, min, max), wrap(value.y, min, max)});
            }
            return runtime.typeError("wrap", arguments);
        }});

       

       
     

        
      

        
        
        
    }

}