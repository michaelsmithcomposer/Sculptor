#pragma once
#include "lib/utilities.hpp"
#include "lib/ui.hpp"
#include <alphalaneous.alphas-ui-pack/API.hpp>

namespace sculptor {

    class Shape;
    class Material;
    class Inspector;
    class ScriptInput;
    class MaterialScroll;
    class MaterialInstance;
    class MaterialSelectPopup;

    class ShapeUI : public CCDrawNode {
    public:

        static ShapeUI* create(Shape* shape) {
            ShapeUI* n = new ShapeUI();
			if (n->init(shape)) {
				n->autorelease();
				return n;
			}
			delete n;
			return nullptr;
        }
        void destroy();
        void removeScriptInput();

        void updateMaterials();
        

    private:

        bool init(Shape* shape);   
        void update(float dt);          

        void onAddMaterialButton();
        void onSelectMaterialButton(MaterialInstance* material);        
        void onEditMaterialButton(MaterialInstance* material);
        void onUnlinkMaterialButton(MaterialInstance* material);
        void onDeleteMaterialButton(MaterialInstance* material);

        Shape* shape = nullptr;    
        BlurBase* base = nullptr;     
        Inspector* inspector = nullptr;    
        ScriptInput* scriptInput = nullptr;
        MaterialScroll* materialScroll = nullptr; 
        MaterialInstance* selectedMaterial = nullptr;
        MaterialSelectPopup* materialSelectPopup = nullptr;

        CCMenuItemSpriteExtra* editButton = nullptr;
        CCMenuItemSpriteExtra* unlinkButton = nullptr;
        CCMenuItemSpriteExtra* deleteButton = nullptr;
          
        static constexpr CCSize size = {100, 125};
        static constexpr float labelHeight = 15;
        static constexpr float rowHeight = 20;

    };

}