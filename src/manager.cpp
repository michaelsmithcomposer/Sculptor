#include "manager.hpp"
#include <asp/fs/File.hpp>
#include <asp/fs.hpp>

#include "shape/shape.hpp"
#include "inspector/valueInput.hpp"
#include "inspector/inspector.hpp"
#include "lang/runtime/functions.hpp"
#include "lang/runtime/annotations.hpp"

#include <alphalaneous.level-storage-api/LevelStorageAPI.hpp>


namespace sculptor {      

    bool Manager::init() {
        if (!CCNode::init()) return false;

        createShader("debug", defaultVert, defaultFrag);
        createShader("roundedRect", defaultVert, roundedRectFrag); 
        createShader("roundedTexture", defaultVert, roundedTextureFrag); 
        createShader("errorWave", defaultVert, errorWaveFrag);    
        createShader("blur", defaultVert, directionalBlurFrag);    

        CCSize size = CCDirector::sharedDirector()->getWinSize();       

        instance = this;
        scheduleUpdate();	   
        setZOrder(99);      
        setContentSize(size);    

        lang::registerFunctions();
        lang::registerAnnotations();
        createMaterialTemplates();
        
        callbackLayer = CallbackLayer::create(size, 0, true, false);
        callbackLayer->setZOrder(1000);
        callbackLayer->touchBeganListeners.push_back([](CCTouch* touch, auto) { TouchBeganEvent().send(touch); });
        callbackLayer->touchMovedListeners.push_back([](CCTouch* touch, auto) { TouchMovedEvent().send(touch); });
        callbackLayer->touchEndedListeners.push_back([](CCTouch* touch, auto) { TouchEndedEvent().send(touch); });
        addChild(callbackLayer);
        
        editorNode = CCNode::create();
        addChild(editorNode);

        

        return true;
    }

    void Manager::onReady() {        
        populateObjectList();                
        
        auto m = createMenuWithButton({20, 20}, Base::create({20, 20})->with(CCSprite::create("plus.png"_spr)), [&](auto){ this->onCreateShapeButton(); });
        m->setPosition(393, 300);
        EditorUI::get()->addChild(m);   
        
        auto json = alpha::level_storage::getSavedValue<matjson::Value>(LevelEditorLayer::get(), "sculptor");
        log::info("Read: {}", json.dump(2));
        Result<> _ = setupFromJson(json);        
    }

    void Manager::onEditorSave() {
        auto json = toJson();
        log::info("Write: {}", json.dump(2));
        alpha::level_storage::setSavedValue(LevelEditorLayer::get(), "sculptor", json);
    }
    void Manager::onEditorExit() {
        
    }    
    
    void Manager::addShape(Shape* shape) {
        editorNode->addChild(shape);
        shapes.push_back(shape);
    }
    void Manager::removeShape(Shape* shape) {
        std::erase(shapes, shape);
        shape->removeFromParent();
    }
    void Manager::addMaterial(unique_ptr<Material> material) {
        materials.push_back(std::move(material));
    }
    void Manager::removeMaterial(Material* material) {
        std::erase_if(materials, [material](const auto& m) { return m.get() == material; });
    }

    void Manager::onCreateShapeButton() {

        addShape(Shape::createDefault(false, editorNode->convertToNodeSpace(getContentSize() / 2)));              
        
        
    }

    

    void Manager::update(float dt) {
        time += dt;
        if (!ready) {
            ready = true;
            onReady();
        }        

        auto scale = LevelEditorLayer::get()->m_objectLayer->getScale();
		editorNode->setPosition(LevelEditorLayer::get()->m_objectLayer->getPosition() + CCPoint{ 0, 90 } * scale);
		editorNode->setScale(scale);

        rotationControlActive = (EditorUI::get()->m_rotationControl && EditorUI::get()->m_rotationControl->m_bVisible);
		scaleControlActive = (EditorUI::get()->m_scaleControl && EditorUI::get()->m_scaleControl->m_bVisible);
		transformControlActive = (EditorUI::get()->m_transformControl && EditorUI::get()->m_transformControl->m_bVisible);

        

    }

    vector<Material*> Manager::getMaterials() {
        vector<Material*> result;
        for (const auto& material : materials) {
            result.push_back(material.get());
        }
        return result;
    }
    vector<Material*> Manager::getMaterialTemplates() {
        vector<Material*> result;
        for (const auto& material : materialTemplates) {
            result.push_back(material.get());
        }
        return result;
    }
    Material* Manager::copyMaterial(Material* material) {
        materials.push_back(std::make_unique<Material>(*material));
        return materials.back().get();
    }
    int Manager::materialId(Material* material) {
        for (int i = 0; i < materials.size(); i++) {
            if (material == materials[i].get()) return i;
        }
        return -1;
    }

    void Manager::scheduleForNextTouchBegan(std::function<void(CCTouch*, CCEvent*)> callback) {
		callbackLayer->touchBeganOnceListeners.push_back(callback);
	}
	void Manager::scheduleForNextTouchEnded(std::function<void(CCTouch*, CCEvent*)> callback) {
		callbackLayer->touchEndedOnceListeners.push_back(callback);
	}

    vector<int> Manager::objectsFromTab(int tab) {
        if (tab >= 0 && tab < objectsByTab.size()) {
            return objectsByTab[tab];
        } else if (tab == -1) {
            return Mod::get()->getSavedValue<vector<int>>("favourite-objects", {});
        } else {
            return {};
        }
    }

    void Manager::populateObjectList() {
        for (auto& item : tempCreateMenuItems()) {    
            int tab = item->m_tabIndex;                          
            if (tab >= objectsByTab.size()) objectsByTab.resize(tab + 1);            
            objectsByTab[tab].push_back(item->m_objectID);
        } 
        tempCreateMenuItems().clear();               
    }

    void Manager::createMaterialTemplates() {
        materialTemplates.push_back(Material::create(MaterialTemplates::solid)); 
        materialTemplates.push_back(Material::create(MaterialTemplates::vertices));  
    }

    matjson::Value Manager::toJson() {
        int id = LevelEditorLayer::get()->getNextFreeEditorLayer({});
        vector<matjson::Value> shapeValues;
        for (const auto& shape : shapes) {            
            shape->addObjectsToGroup(id);
            shapeValues.push_back(shape->toJson());
        }
        vector<string> materialValues;
        for (const auto& material : materials) {
            materialValues.push_back(material->source);
        }
        return matjson::makeObject({{"shapes", shapeValues}, {"materials", materialValues}, {"id", id}});
    }
    Result<> Manager::setupFromJson(const matjson::Value& value) {        
        GEODE_UNWRAP_INTO(vector<string> materialValues, value["materials"].as<vector<string>>());
        for (const auto& source : materialValues) {
            addMaterial(Material::create(source));
        }
        for (const auto& shapeValue : value["shapes"]) {
            GEODE_UNWRAP_INTO(Shape* shape, Shape::fromJson(shapeValue));
            addShape(shape);
        }
        log::info("SETUP!");
        GEODE_UNWRAP_INTO(int id, value["id"].as<int>());
        removeObjectsById(id);
        return Ok();
    }

}