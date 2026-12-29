#include "materialInstance.hpp"
#include "material.hpp"
#include "shape/shape.hpp"

namespace sculptor {

    unique_ptr<MaterialInstance> MaterialInstance::create(Material* material, Shape* shape) {        
        auto m = std::make_unique<MaterialInstance>(material, shape);
        auto mg = m.get();
        m->materialEditedListener = MaterialEditedEvent(material).listen([mg, material]() {
            mg->rebuild(); 
            mg->shape->onMaterialEdited(material);
            return ListenerResult::Propagate;             
        });
        m->rebuild();
        return m;
    }

    void MaterialInstance::setSource(string source) {
        material->setSource(source);
    }

    void MaterialInstance::removeObjects() {
        for (auto& object : objects) { 
            auto layer = LevelEditorLayer::get();
            if (layer->findGameObject(object->m_uniqueID)) {
                EditorUI::get()->deselectObject(object);
                LevelEditorLayer::get()->removeObject(object, true);	
            }            			
        }
        objects.clear();
    }
    void MaterialInstance::evaluate() {
        scriptResult = material->evaluate(shape->pathData());
    }
    void MaterialInstance::rebuild() {
        evaluate();
        if (GEODE_UNWRAP_IF_OK(result, scriptResult)) {
            removeObjects();     
            auto objectStates = result.objects;               
            for (auto& object : objectStates) {                
                object.groups.append_range(getObjectGroups(shape->getAnchorObject()));
            }
            auto arr = LevelEditorLayer::get()->createObjectsFromString(objectStatesAsString(objectStates), true, true);
            for (const auto& object : CCArrayExt<GameObject*>(arr)) {
                objects.push_back(object);
            }	
        }
                
    }


}