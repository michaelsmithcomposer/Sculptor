#pragma once
#include "lib/utilities.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor {

    class Material;

    class MaterialEditedEvent : public Event<MaterialEditedEvent, bool(), Material*> {
    public:
        using Event::Event;
    };   
    
    class MaterialCreatedEvent : public Event<MaterialCreatedEvent, bool(), Material*> {
    public:
        using Event::Event;
    }; 

    class MaterialDeletedEvent : public Event<MaterialDeletedEvent, bool(), Material*> {
    public:
        using Event::Event;
    }; 

    class Material {  
    public:

        static unique_ptr<Material> create(string source) {
            Material m;
            m.source = source;
            return std::make_unique<Material>(m);
        }
        void setSource(string source) {
            this->source = std::move(source);
            MaterialEditedEvent(this).send();            
        }
        lang::ScriptResult evaluate(lang::PathCallback callback) {
            return lang::Runtime(callback).executeScript(source);
        }
        CCNode* thumbnail() {            
            auto maybeResult = lang::Runtime([&](PathEffects effects) { return PathData::createDefault(effects); }).executeScript(source);
            if (GEODE_UNWRAP_IF_OK(result, maybeResult)) {
                return renderObjectStates(result.objects);
            }
            return nullptr;                        
        }
        string name() {
            return lang::scriptName(source);
        }

        
        string source;

    };   

    namespace Materials {
        static string solid = R"(    
            #name solid        
            for tri in triangles() {
                t = triangle_transform(tri)
                obj(id: 693, transform: t)
            }
        )";
        static string vertices = R"(         
            #name vertices  
            for v in vertices() {                
                obj(1, transform(v))
            }
        )";
    }

}