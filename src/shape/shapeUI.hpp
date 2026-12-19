#pragma once
#include "lib/utilities.hpp"
#include "lib/ui.hpp"
#include <alphalaneous.alphas-ui-pack/API.hpp>

namespace sculptor {

    class Shape;
    class Material;
    class MaterialScroll;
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

        void updateMaterials();

    private:

        bool init(Shape* shape);   
        void update(float dt);          

        void onSelectMaterialButton(Material* material);
        void onAddMaterialButton();

        Shape* shape = nullptr;    
        BlurBase* base = nullptr;    
        Material* selectedMaterial = nullptr;
        MaterialScroll* materialScroll = nullptr; 
        MaterialSelectPopup* materialSelectPopup = nullptr;

        CCMenuItemSpriteExtra* editButton = nullptr;
        CCMenuItemSpriteExtra* copyButton = nullptr;
        CCMenuItemSpriteExtra* deleteButton = nullptr;
          
        static constexpr CCSize size = {100, 125};
        static constexpr float labelHeight = 15;
        static constexpr float rowHeight = 20;

    };

}