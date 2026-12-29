#include "lang/runtime/functions.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    void registerListFunctions() {      
        
        fn({"len", {{"list", List{}}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<List>()) {
                auto& [list] = *a;
                return Ok(static_cast<float>(list.elements.size()));
            }            
            return runtime.typeError("len", arguments);
        }});

        fn({"range", {{"start", 0.f}, {"end", 0.f}}, [](Runtime& runtime, Arguments arguments) -> MaybeValue {
            if (auto a = arguments.as<float, float>()) {
                auto& [s, e] = *a;
                int start = static_cast<int>(s);
                int end = static_cast<int>(e);
                List list;
                if (start < end) {
                    for (int i = start; i < end; i++) {
                        list.elements.push_back(static_cast<float>(i));
                    }
                } else if (start > end) {
                    for (int i = start; i > end; i--) {
                        list.elements.push_back(static_cast<float>(i));
                    }
                } else {
                    list.elements.push_back(s);
                }
                return Ok(list);
            }            
            return runtime.typeError("range", arguments);
        }});

        

    }

}