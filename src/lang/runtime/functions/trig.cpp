#include "lang/runtime/functions.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    void registerTrigFunctions() {      
        
        fn({"sin", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(sinf(CC_DEGREES_TO_RADIANS(value)));
            }
            return runtime.typeError("sin", arguments);
        }});

        fn({"cos", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(cosf(CC_DEGREES_TO_RADIANS(value)));
            }
            return runtime.typeError("cos", arguments);
        }});

        fn({"tan", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(tanf(CC_DEGREES_TO_RADIANS(value)));
            }
            return runtime.typeError("tan", arguments);
        }});

        fn({"asin", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(CC_RADIANS_TO_DEGREES(asinf(value)));
            }
            return runtime.typeError("asin", arguments);
        }});

        fn({"acos", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(CC_RADIANS_TO_DEGREES(acosf(value)));
            }
            return runtime.typeError("acos", arguments);
        }});

        fn({"atan", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float>()) {
                auto& [value] = *a;
                return Ok(CC_RADIANS_TO_DEGREES(atanf(value)));
            }
            return runtime.typeError("atan", arguments);
        }});
        
        fn({"atan2", {{"y", 0.f}, {"x", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [y, x] = *a;
                return Ok(CC_RADIANS_TO_DEGREES(atan2f(y, x)));
            }
            return runtime.typeError("atan2", arguments);
        }});
        
    }

}