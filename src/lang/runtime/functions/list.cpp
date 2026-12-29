#include "lang/runtime/functions.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    void registerListFunctions() {      
        
        // fn({"distance", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
        //     if (auto a = arguments.as<float, float>()) {
        //         auto& [l, r] = *a;
        //         return Ok(abs(l - r));
        //     }
        //     if (auto a = arguments.as<Point, Point>()) {
        //         auto& [l, r] = *a;
        //         return Ok(l.getDistance(r));
        //     }
        //     return runtime.typeError("distance", arguments);
        // }});

        

    }

}