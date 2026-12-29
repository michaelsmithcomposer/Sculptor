#include "lang/runtime/functions.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    void registerPathFunctions() {      
        
        fn({"vertices", {}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            return listFromVector<Point>(runtime.pathData.vertices);
        }});

        fn({"edges", {}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            return listFromVector<Line>(runtime.pathData.edges);
        }});

        fn({"triangles", {}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            List result;
            for (const auto& path : runtime.pathData.triangles) {
                if (path.points.size() == 3) result.elements.push_back(Triangle{path.points[0], path.points[1], path.points[2]});
            }
            return Ok(result);
        }});

        fn({"paths", {}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            List result;
            for (const auto& path : runtime.pathData.paths) {
                List inner;
                for (const auto& point : path.points) {
                    inner.elements.push_back(point);
                }
                result.elements.push_back(inner);
            }
            return Ok(result);
        }});

        fn({"polygons", {}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            List result;
            for (const auto& path : runtime.pathData.polygons) {
                List inner;
                for (const auto& point : path.points) {
                    inner.elements.push_back(point);
                }
                result.elements.push_back(inner);
            }
            return Ok(result);
        }});

        fn({"centroid", {}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            return Ok(Path(runtime.pathData.vertices).centroid());
        }});

        fn({"uv", {{"point", Point{0, 0}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<Point>()) {
                auto& [point] = *a;
                CCRect bounds = Path(runtime.pathData.vertices).bounds();
                return Ok(Point{
                    inverseLerp(bounds.origin.x, bounds.origin.x + bounds.size.width, point.x),
                    inverseLerp(bounds.origin.y, bounds.origin.y + bounds.size.height, point.y)
                });
            }
            return runtime.typeError("uv", arguments);
        }});
        
        fn({"from_uv", {{"point", Point{0, 0}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<Point>()) {
                auto& [point] = *a;
                CCRect bounds = Path(runtime.pathData.vertices).bounds();
                return Ok(Point{
                    lerp(bounds.origin.x, bounds.origin.x + bounds.size.width, point.x),
                    lerp(bounds.origin.y, bounds.origin.y + bounds.size.height, point.y)
                });
            }
            return runtime.typeError("from_uv", arguments);
        }});

        
        
    }

}