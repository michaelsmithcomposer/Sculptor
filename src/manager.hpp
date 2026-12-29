#pragma once
#include "lib/utilities.hpp"


#include "material/material.hpp"


namespace sculptor {

    class Shape;
    class ValueInput;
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

        void onEditorSave();
        void onEditorExit();        

        void addShape(Shape* shape);
        void removeShape(Shape* shape);
        void addMaterial(unique_ptr<Material> material);
        void removeMaterial(Material* material);

        vector<Material*> getMaterials();
        vector<Material*> getMaterialTemplates();
        Material* copyMaterial(Material* material);
        int materialId(Material* material);        

        void scheduleForNextTouchBegan(std::function<void(CCTouch*, CCEvent*)>);
		void scheduleForNextTouchEnded(std::function<void(CCTouch*, CCEvent*)>);
        vector<int> objectsFromTab(int tab);

        matjson::Value toJson();
        Result<> setupFromJson(const matjson::Value& value);



        CCNode* editorNode = nullptr;

        bool rotationControlActive = false;
		bool scaleControlActive = false;
		bool transformControlActive = false;  

               
        
    private:

        bool init();
        void onReady();
        void onCreateShapeButton();
        void update(float dt);
     
        void populateObjectList();
        void createMaterialTemplates();

        inline static Manager* instance = nullptr;
        float time = 0;
        bool ready = false;        

        //

        vector<Shape*> shapes;
        vector<unique_ptr<Material>> materials; 
        vector<unique_ptr<Material>> materialTemplates;

        //

        CallbackLayer* callbackLayer;

        //        

        vector<vector<int>> objectsByTab;

        
        //
        Ref<ColorSelectPopup> popup;
    
        

    };

    inline Manager* manager() { return Manager::get(); }



}

