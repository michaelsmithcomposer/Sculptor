#include "lang/runtime/functions.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    void registerMiscFunctions() {      
        
        fn({
            "obj", {
                {"id", ObjectId{1}},
                {"transform", Transform{{0,0}, {0,0}, {0,0}, false, false}},                
                {"zLayer", 0.f},
                {"zOrder", 0.f},
                {"editorLayer", 0.f},
                {"color", ColorChannel{1}},
                {"hsv", Hsv{0, 0, 0, true, true}},
                {"color2", ColorChannel{1}},
                {"hsv2", Hsv{0, 0, 0, true, true}},
                {"groups", List{}}
            }, 
            [](Runtime& runtime, Arguments arguments) -> MaybeValue {
                if (auto args = arguments.as<ObjectId, Transform, float, float, float, ColorChannel, Hsv, ColorChannel, Hsv, List>()) {
                    auto& [id, transform, zLayer, zOrder, editorLayer, color, hsv, color2, hsv2, groupList] = *args;
                    std::vector<int> groups;
                    for (const auto& element : groupList.elements) {                       
                        auto groupId = as<float>(element);
                        if (groupId.isOk()) groups.push_back(static_cast<int>(groupId.unwrap()));
                    }
                    auto obj = ObjectState{
                        .id = id.value,
                        .position = transform.position,
                        .rotation = transform.rotation,
                        .scale = transform.scale,
                        .flipX = transform.flipX,
                        .flipY = transform.flipY,
                        .zLayer = static_cast<int>(zLayer),
                        .zOrder = static_cast<int>(zOrder),
                        .editorLayer = static_cast<int>(editorLayer),
                        .color = color.value,
                        .hsv = cchsv(hsv.h, hsv.s, hsv.v, hsv.absS, hsv.absV),
                        .secondaryColor = color2.value,
                        .secondaryHsv = cchsv(hsv2.h, hsv2.s, hsv2.v, hsv2.absS, hsv2.absV),
                        .groups = groups
                    };
                    runtime.objects.push_back(obj);      
                    return Ok(std::monostate{});              
                }    
                return runtime.typeError("obj", arguments);
                
            }
        });       
    
        fn({"print", {{"value", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            Value value = arguments.arguments[0].value;
            runtime.log.push_back(fmt::format("{}", value));
            return Ok(std::monostate{});
        }});
        
    }

}