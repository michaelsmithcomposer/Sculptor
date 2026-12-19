#pragma once
#include "lib/utilities.hpp" 
#include <alphalaneous.alphas-ui-pack/API.hpp>

namespace sculptor {

    class Material;

    class MaterialSelectPopup : public Popup {
    public:

        static MaterialSelectPopup* create(std::function<void(Material*)> callback) {
            MaterialSelectPopup* n = new MaterialSelectPopup();
            if (n->init(callback)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }

    private:
        
        bool init(std::function<void(Material*)> callback);

        std::function<void(Material*)> callback;

        static constexpr CCSize size = {150, 150};
        static constexpr float labelHeight = 18;
        static constexpr float rowHeight = 32;

    };

    
}