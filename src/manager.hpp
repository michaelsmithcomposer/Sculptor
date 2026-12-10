#pragma once
#include "lib/utilities.hpp"

#include "ui/objectSelectPopup.hpp"
#include "ui/scriptInput.hpp"


namespace sculptor {

    class Manager : public CCNode {
    public:
        static Manager* create() {
            Manager* n = new Manager();
            if (n->init()) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }        
        static Manager* get() { return instance; }

        void scheduleForNextTouchBegan(std::function<void(CCTouch*, CCEvent*)>);
		void scheduleForNextTouchEnded(std::function<void(CCTouch*, CCEvent*)>);
        vector<int> objectsFromTab(int tab);

        CCNode* editorNode = nullptr;

        bool rotationControlActive = false;
		bool scaleControlActive = false;
		bool transformControlActive = false;  

        
        
    private:

        bool init();
        void onReady();
        void update(float dt);

        void readFile();
        void populateObjectList();

        inline static Manager* instance = nullptr;
        float time = 0;
        bool ready = false;        

        //

        CallbackLayer* callbackLayer;

        //

        Ref<ObjectSelectPopup> popup;

        vector<vector<int>> objectsByTab;

        ScriptInput* scriptInput;

        

    };

    inline Manager* manager() { return Manager::get(); }



}

