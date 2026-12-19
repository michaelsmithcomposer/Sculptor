#pragma once
#include "lib/utilities.hpp"

#include "ui/objectSelectPopup.hpp"
#include "ui/scriptInput.hpp"
#include "material/material.hpp"


namespace sculptor {

    class Shape;
    class Material;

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

        vector<Material*> getMaterials();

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
     
        void populateObjectList();

        inline static Manager* instance = nullptr;
        float time = 0;
        bool ready = false;        

        //

        vector<Shape*> shapes;
        vector<unique_ptr<Material>> materials; 

        //

        CallbackLayer* callbackLayer;

        //

        Ref<ObjectSelectPopup> popup;

        vector<vector<int>> objectsByTab;

        
        //

    
        

    };

    inline Manager* manager() { return Manager::get(); }



}

