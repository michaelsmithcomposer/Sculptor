#include "lang/runtime/functions.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    void registerVectorFunctions() {      
        
        fn({"distance", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(abs(l - r));
            }
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(l.getDistance(r));
            }
            return runtime.typeError("distance", arguments);
        }});

        fn({"dot", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {            
            if (auto a = arguments.as<Point, Point>()) {
                auto& [l, r] = *a;
                return Ok(l.dot(r));
            }
            return runtime.typeError("dot", arguments);
        }});

        fn({"length", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [l] = *a;
                return Ok(abs(l));
            }
            if (auto a = arguments.as<Point>()) {
                auto& [l] = *a;
                return Ok(l.getLength());
            }
            return runtime.typeError("length", arguments);
        }});
        
        fn({"normalize", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {            
            if (auto a = arguments.as<Point>()) {
                auto& [l] = *a;
                return Ok(l.normalize());
            }
            return runtime.typeError("normalize", arguments);
        }});

    }

}