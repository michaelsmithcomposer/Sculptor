#include "annotations.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    void registerAnnotations() {
        registerAnnotation({
            "in",
            {"name"},
            [](auto) { return Signature{{{"value", 0.f}, {"leadingDigits", 3.f}, {"trailingDigits", 2.f}}}; },
            [](Runtime& runtime, IdArguments idArguments, Arguments arguments) -> MaybeErrors {                
                string name = idArguments.get("name");
                Argument valueArgument = arguments.getArgument("value");
                if (GEODE_UNWRAP_IF_OK(leadingDigits, as<float>(arguments.get("leadingDigits")))) {
                    if (GEODE_UNWRAP_IF_OK(trailingDigits, as<float>(arguments.get("trailingDigits")))) {
                        runtime.inputs.push_back(Input{
                            name, 
                            arguments.get("value"), 
                            static_cast<int>(leadingDigits), 
                            static_cast<int>(trailingDigits),
                            runtime.indexOf(valueArgument.start),
                            runtime.indexOf(valueArgument.end)
                        });
                        return Ok();
                    }
                }                
                return runtime.typeError("in", arguments).asErr();                
            }            
        });
    }

}