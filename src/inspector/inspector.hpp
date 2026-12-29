#pragma once
#include "lib/utilities.hpp"
#include "lang/types.hpp"
#include <alphalaneous.alphas-ui-pack/API.hpp>

namespace sculptor {

    using namespace lang;

    class BlurBase;
    class MaterialInstance;

    class Inspector : public CCNode {
    public:

        static Inspector* create(MaterialInstance* materialInstance) {
            Inspector* n = new Inspector();
			if (n->init(materialInstance)) {
				n->autorelease();
				return n;
			}
			delete n;
			return nullptr;
        }

        //TODO MOVE BACK
        void setMaterialInput(string name, Value value);

    private:

        bool init(MaterialInstance* materialInstance);        

        void updateUi();
       
        

        MaterialInstance* materialInstance;
        BlurBase* base;
        CCNode* baseNode;
        CCNode* contentNode;    
        alpha::ui::AdvancedScrollLayer* scroll;    
        //CCNode* scrollNode;

        static constexpr CCSize size = {96, 150};
        static constexpr float labelHeight = 15;

    }; 

}