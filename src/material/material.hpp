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
        void insertSource(size_t i, string str) {
            this->source.insert(i, str); 
            MaterialEditedEvent(this).send();    
        }
        void replaceSource(size_t i, size_t size, string str) {
            this->source.replace(i, size, str);
            MaterialEditedEvent(this).send();   
        }
        lang::ScriptResult evaluate(PathData pathData) {
            return lang::Runtime(pathData).doScript(source);
        }
        CCNode* thumbnail() {            
            auto maybeResult = lang::Runtime(PathData::createDefault()).doScript(source);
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

    namespace MaterialTemplates {
        static string solid = 

R"(#name solid    
#input id {ObjectId(693)}
#input color {ColorChannel(1)}
for tri in triangles() {
    t = triangle_transform(tri)
    obj(id, t, color: color)
})";

        static string vertices = 
        
R"(#name vertices  
#input id {ObjectId(693)}
#input color {ColorChannel(1)}
for v in vertices() {                
    obj(id, Transform(v), color: color)
})";

    }

}