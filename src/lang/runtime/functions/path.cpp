#include "lang/runtime/functions.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    void registerPathFunctions() {           

        fn({"uv", {{"pathData", std::monostate{}}, {"point", Point{0, 0}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<PathData, Point>()) {
                auto& [pathData, point] = *a;
                CCRect bounds = pathData.bounds;
                return Ok(Point{
                    inverseLerp(bounds.origin.x, bounds.origin.x + bounds.size.width, point.x),
                    inverseLerp(bounds.origin.y, bounds.origin.y + bounds.size.height, point.y)
                });
            }
            return runtime.typeError("uv", arguments);
        }});
        
        fn({"from_uv", {{"pathData", std::monostate{}}, {"point", Point{0, 0}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<PathData, Point>()) {
                auto& [pathData, point] = *a;
                CCRect bounds = pathData.bounds;
                return Ok(Point{
                    lerp(bounds.origin.x, bounds.origin.x + bounds.size.width, point.x),
                    lerp(bounds.origin.y, bounds.origin.y + bounds.size.height, point.y)
                });
            }
            return runtime.typeError("from_uv", arguments);
        }});

        fn({"inflate", {{"pathData", std::monostate{}}, {"amount", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<PathData, float>()) {
                auto& [pathData, amount] = *a;
                return Ok(pathData.inflate(amount));
            }
            return runtime.typeError("inflate", arguments);
        }});

        
        
    }

}