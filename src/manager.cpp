#include "manager.hpp"
#include <asp/fs/File.hpp>
#include <asp/fs.hpp>

#include "shape/shape.hpp"
#include "lang/runtime/metaDirectives.hpp"
#include "ui/numberInput.hpp"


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
        setZOrder(1000);      
        setContentSize(size);    
        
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

        lang::registerFunctions();
        lang::registerMetaDirectives();
        populateObjectList();        
        

        materials.push_back(Material::create(Materials::solid));       
        materials.push_back(Material::create(Materials::vertices));        

        shapes.push_back(Shape::createDefault(false));        
        // shapes.front()->addMaterial(materials.front().get());
      

        // auto e = ScriptInput::create(shapes.front()->materials.front().get());
        // e->setPosition(200, 0);
        // editorNode->addChild(e); 

        

    

      
         
        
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

}