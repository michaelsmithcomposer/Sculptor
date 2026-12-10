#include "manager.hpp"
#include <asp/fs/File.hpp>
#include <asp/fs.hpp>

#include "shape.hpp"
#include "ui/numberInput.hpp"



namespace sculptor {    

    bool Manager::init() {
        if (!CCNode::init()) return false;

        createShader("debug", defaultVert, defaultFrag);
        createShader("roundedRect", defaultVert, roundedRectFrag); 
        createShader("errorWave", defaultVert, errorWaveFrag);        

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

        populateObjectList(); 

        auto menu = createMenuWithButton({25, 25}, Base::create({25, 25})->with(CCSprite::create("plus.png"_spr)), [this](auto) { 
            this->popup = ObjectSelectPopup::create([](int i) { log::info("{}", i); });
            this->popup->show();
        });
        menu->setPosition(223, 150);
        editorNode->addChild(menu);       

        scriptInput = ScriptInput::create();
        editorNode->addChild(scriptInput);

        // auto dir = Mod::get()->getSaveDir();
        // auto path = dir / "test.scmat2";
        // File file = File::create(path).unwrap();        
        // file.close();    
        
        schedule(schedule_selector(Manager::readFile), 0.5);

        // string utf8 = path.string();
        // int n = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), (int)utf8.size(), nullptr, 0);
        // std::wstring wide(n, L'\0');
        // MultiByteToWideChar(CP_UTF8, 0, utf8.data(), (int)utf8.size(), wide.data(), n);
        // auto r = reinterpret_cast<INT_PTR>(ShellExecuteW(nullptr, L"openas", wide.c_str(), nullptr, nullptr, SW_SHOWNORMAL));        
        
    }

    void Manager::readFile() {
        scriptInput->evaluate();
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
        // for (auto& tab : objectsByTab) {            
        //     std::ranges::sort(tab);            
        // }        
    }

}