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

    void MaterialInstance::rebuild() {
        scriptResult = material->evaluate([&](PathEffects effects) { return shape->pathData(effects); });
        if (scriptResult.isErr()) {
            log::info("Material {} failed to build: {}", material->name(), material->source);
            return;
        }

        for (auto& object : objects) { 
            EditorUI::get()->deselectObject(object);
            LevelEditorLayer::get()->removeObject(object, true);				
        }
        objects.clear();
        auto arr = LevelEditorLayer::get()->createObjectsFromString(objectStatesAsString(scriptResult.unwrap().objects), true, true);
        for (const auto& object : CCArrayExt<GameObject*>(arr)) {
            objects.push_back(object);
        }	        
    }


}