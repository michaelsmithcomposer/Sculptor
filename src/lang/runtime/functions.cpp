#include "functions.hpp"
#include "lang/runtime/runtime.hpp"
#include "lib/objectState.hpp"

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
            return runtime.typeError("negate", arguments);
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
            return runtime.typeError("add", arguments);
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
            return runtime.typeError("subtract", arguments);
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
            return runtime.typeError("multiply", arguments);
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
            return runtime.typeError("divide", arguments);
        }});
        registerFunction({"modulo", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(std::fmod(r + std::fmod(l, r), r));
            }            
            return runtime.typeError("modulo", arguments);
        }});
        registerFunction({"pow", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [l, r] = *a;
                return Ok(std::powf(l, r));
            }            
            return runtime.typeError("pow", arguments);
        }});
        //
        registerFunction({"equals", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            Value l = arguments.get("lhs");
            Value r = arguments.get("rhs");
            if constexpr (std::is_same_v<std::decay_t<decltype(l)>, std::decay_t<decltype(r)>>) return Ok(l == r);
            else return Ok(false);            
            return runtime.typeError("equals", arguments);
        }});
        registerFunction({"not_equals", {{"lhs", 0.f}, {"rhs", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            Value l = arguments.get("lhs");
            Value r = arguments.get("rhs");
            if constexpr (std::is_same_v<std::decay_t<decltype(l)>, std::decay_t<decltype(r)>>) return Ok(l != r);
            else return Ok(true);            
            return runtime.typeError("not_equals", arguments);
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
            return runtime.typeError("less", arguments);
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
            return runtime.typeError("less_inclusive", arguments);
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
            return runtime.typeError("greater", arguments);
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
            return runtime.typeError("greater_inclusive", arguments);
        }});
        //
        registerFunction({"not", {{"value", true}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<bool>()) {
                auto& [v] = *a;
                return Ok(!v);
            }            
            return runtime.typeError("not", arguments);
        }});
        registerFunction({"and", {{"lhs", true}, {"rhs", true}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<bool, bool>()) {
                auto& [l, r] = *a;
                return Ok(l && r);
            }            
            return runtime.typeError("and", arguments);
        }});
        registerFunction({"or", {{"lhs", true}, {"rhs", true}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<bool, bool>()) {
                auto& [l, r] = *a;
                return Ok(l || r);
            }            
            return runtime.typeError("or", arguments);
        }});
        //
        registerFunction({"point", {{"x", 0.f}, {"y", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [x, y] = *a;
                return Ok(Point{x, y});
            }            
            return runtime.typeError("point", arguments);
        }});
        registerFunction({"line", {{"a", Point{0, 0}}, {"b", Point{0, 0}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Point, Point>()) {
                auto& [a, b] = *args;
                return Ok(Line{a, b});
            }            
            return runtime.typeError("line", arguments);
        }});
        registerFunction({"triangle", {{"a", Point{0, 0}}, {"b", Point{0, 0}}, {"c", Point{0, 0}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Point, Point, Point>()) {
                auto& [a, b, c] = *args;
                return Ok(Triangle{a, b, c});
            }            
            return runtime.typeError("triangle", arguments);
        }});
        registerFunction({"box", {{"a", Point{0, 0}}, {"b", Point{0, 0}}, {"width", 1.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Point, Point, float>()) {
                auto& [a, b, width] = *args;
                return Ok(Box{a, b, width});
            }            
            return runtime.typeError("box", arguments);
        }});
        registerFunction({"transform", {{"position", Point{0, 0}}, {"rotation", Point{0, 0}}, {"scale", Point{1, 1}}, {"flipX", false}, {"flipY", false}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Point, Point, Point, bool, bool>()) {
                auto& [position, rotation, scale, flipX, flipY] = *args;
                return Ok(Transform{position, rotation, scale, flipX, flipY});
            }            
            return runtime.typeError("transform", arguments);
        }});
        registerFunction({"hsv", {{"hue", 0.f}, {"saturation", 0.f}, {"value", 0.f}, {"absoluteSaturation", true}, {"absoluteValue", true}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<float, float, float, bool, bool>()) {
                auto& [hue, saturation, value, absoluteSaturation, absoluteValue] = *args;
                return Ok(HSV{hue, saturation, value, absoluteSaturation, absoluteValue});
            }            
            return runtime.typeError("hsv", arguments);
        }});
        //
        registerFunction({"get", {{"list", List{{0.f}}}, {"index", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<List, float>()) {
                auto& [list, index] = *args;
                int i = static_cast<int>(index);
                if (i >= list.elements.size()) return runtime.error(fmt::format("list index out of bounds: {}", i), arguments.arguments[1].start, arguments.arguments[1].end);
                return Ok(list.elements.at(i));
            }            
            return runtime.typeError("get", arguments);
        }});
        //
        registerFunction({"log", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            Value value = arguments.arguments[0].value;
            runtime.log.push_back(fmt::format("{}", value));
            return Ok(std::monostate{});
        }});
        //
        registerFunction({"vertices", {}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            return listFromVector<Point>(runtime.pathData.vertices);
        }});
        registerFunction({"edges", {}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            return listFromVector<Line>(runtime.pathData.edges);
        }});
        registerFunction({"triangles", {}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            List result;
            for (const auto& path : runtime.pathData.triangles) {
                if (path.points.size() == 3) result.elements.push_back(Triangle{path.points[0], path.points[1], path.points[2]});
            }
            return Ok(result);
        }});
        registerFunction({"paths", {}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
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
        registerFunction({"polygons", {}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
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
        //
        registerFunction({"triangle_transform", {{"triangle", std::monostate{}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Triangle>()) {
                auto& [triangle] = *args;
                Point position = lerp(triangle.a, triangle.c, 0.5);
				Point basisX = triangle.b - triangle.a;
				Point basisY = triangle.c - triangle.b;
				float angleX = atan2(basisX.y, basisX.x);
				float angleY = atan2(basisY.y, basisY.x);
				float epsilon = 0.01;
				return Ok(Transform{
					.position = position,
					.rotation = Point{CC_RADIANS_TO_DEGREES(angleX), CC_RADIANS_TO_DEGREES(angleY + HALF_PI)},
					.scale = Point{basisX.getLength() / gdUnit + epsilon, basisY.getLength() / gdUnit + epsilon},
					.flipY = true
				});
            }            
            return runtime.typeError("triangle_transform", arguments);
        }});
        //
        registerFunction({"obj", {
                {"id", 1.f},
                {"transform", Transform{{0,0}, {0,0}, {0,0}, false, false}},                
                {"zLayer", 0.f},
                {"zOrder", 0.f},
                {"editorLayer", 0.f},
                {"color", 1.f},
                {"hsv", HSV{0, 0, 0, true, true}},
                {"color2", 1.f},
                {"hsv2", HSV{0, 0, 0, true, true}},
                {"groups", List{}}
            }, 
            [](Runtime& runtime, Arguments arguments) -> MaybeValue {
                if (auto args = arguments.as<float, Transform, float, float, float, float, HSV, float, HSV, List>()) {
                    auto& [id, transform, zLayer, zOrder, editorLayer, color, hsv, color2, hsv2, groupList] = *args;
                    std::vector<int> groups;
                    for (const auto& element : groupList.elements) {                       
                        auto groupID = as<float>(element);
                        if (groupID.isOk()) groups.push_back(static_cast<int>(groupID.unwrap()));
                    }
                    auto obj = ObjectState{
                        .id = static_cast<int>(id),
                        .position = transform.position,
                        .rotation = transform.rotation,
                        .scale = transform.scale,
                        .flipX = transform.flipX,
                        .flipY = transform.flipY,
                        .zLayer = static_cast<int>(zLayer),
                        .zOrder = static_cast<int>(zOrder),
                        .editorLayer = static_cast<int>(editorLayer),
                        .color = static_cast<int>(color),
                        .hsv = cchsv(hsv.hue, hsv.saturation, hsv.value, hsv.absoluteSaturation, hsv.absoluteValue),
                        .secondaryColor = static_cast<int>(color2),
                        .secondaryHsv = cchsv(hsv2.hue, hsv2.saturation, hsv2.value, hsv2.absoluteSaturation, hsv2.absoluteValue),
                        .groups = groups
                    };
                    runtime.objects.push_back(obj);      
                    return Ok(std::monostate{});              
                }    
                return runtime.typeError("obj", arguments);
                
            }
        });

    }

}