#include "lang/runtime/functions.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    void registerConstructorFunctions() {      
        
        fn({"vec", {{"x", 0.f}, {"y", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [x, y] = *a;
                return Ok(Point{x, y});
            }                      
            return runtime.typeError("vec", arguments);
        }});

        fn({"Point", {{"x", 0.f}, {"y", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [x, y] = *a;
                return Ok(Point{x, y});
            }                      
            return runtime.typeError("Point", arguments);
        }});

        fn({"Line", {{"a", Point{0, 0}}, {"b", Point{0, 0}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Point, Point>()) {
                auto& [a, b] = *args;
                return Ok(Line{a, b});
            }            
            return runtime.typeError("Line", arguments);
        }});

        fn({"Triangle", {{"a", Point{0, 0}}, {"b", Point{0, 0}}, {"c", Point{0, 0}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Point, Point, Point>()) {
                auto& [a, b, c] = *args;
                return Ok(Triangle{a, b, c});
            }            
            return runtime.typeError("Triangle", arguments);
        }});

        fn({"Box", {{"a", Point{0, 0}}, {"b", Point{0, 0}}, {"width", 1.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Point, Point, float>()) {
                auto& [a, b, width] = *args;
                return Ok(Box{a, b, width});
            }            
            return runtime.typeError("Box", arguments);
        }});

        fn({"Transform", {{"position", Point{0, 0}}, {"rotation", Point{0, 0}}, {"scale", Point{1, 1}}, {"flipX", false}, {"flipY", false}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Point, Point, Point, bool, bool>()) {
                auto& [position, rotation, scale, flipX, flipY] = *args;
                return Ok(Transform{position, rotation, scale, flipX, flipY});
            }            
            return runtime.typeError("Transform", arguments);
        }});    

        fn({"ObjectId", {{"value", 1.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<float>()) {
                auto& [value] = *args;
                int id = static_cast<int>(value);
                return Ok(ObjectId{ isValidObjectId(id) ? id : 1 });
            }            
            return runtime.typeError("ObjectId", arguments);
        }});

        fn({"ColorChannel", {{"value", 1.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<float>()) {
                auto& [value] = *args;
                return Ok(ColorChannel{static_cast<int>(value)});
            }            
            return runtime.typeError("ColorChannel", arguments);
        }});

        fn({"Color", {{"r", 0.f}, {"g", 0.f}, {"b", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<float, float, float>()) {
                auto& [r, g, b] = *args;
                return Ok(Color{r, g, b});
            }            
            return runtime.typeError("Color", arguments);
        }});

        fn({"Hsv", {{"h", 0.f}, {"s", 0.f}, {"v", 0.f}, {"absS", true}, {"absV", true}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<float, float, float, bool, bool>()) {
                auto& [h, s, v, absS, absV] = *args;
                return Ok(Hsv{h, s, v, absS, absV});
            }            
            return runtime.typeError("hsv", arguments);
        }});  

        fn({"to_hsv", {{"value", Hsv{}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Hsv>()) {
                auto& [value] = *args;
                return Ok(value);
            }   
            if (auto args = arguments.as<Color>()) {
                auto& [value] = *args;
                return Ok(value.toHsv());
            }              
            return runtime.typeError("to_hsv", arguments);
        }});  
        
        //

        fn({"triangle_transform", {{"triangle", std::monostate{}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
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

        fn({"box_transform", {{"box", std::monostate{}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Box>()) {
                auto& [box] = *args;
                Point position = lerp(box.a, box.b, 0.5);
                Point offset = box.a - box.b;
                float rotation = CC_RADIANS_TO_DEGREES(atan2(offset.y, offset.x));
				return Ok(Transform{
					.position = position,
					.rotation = Point{rotation, rotation},
					.scale = Point{offset.getLength() / gdUnit, box.width}					
				});
            }            
            return runtime.typeError("box_transform", arguments);
        }});   

        fn({"line_transform", {{"line", std::monostate{}}, {"width", 1.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto args = arguments.as<Line, float>()) {
                auto& [line, width] = *args;
                Point position = lerp(line.a, line.b, 0.5);
                Point offset = line.a - line.b;
                float rotation = CC_RADIANS_TO_DEGREES(atan2(offset.y, offset.x));
				return Ok(Transform{
					.position = position,
					.rotation = Point{rotation, rotation},
					.scale = Point{offset.getLength() / gdUnit, width}					
				});
            }            
            return runtime.typeError("line_transform", arguments);
        }});  
        
    }

}