#pragma once
#include "lib/utilities.hpp"
#include "lib/ui/ui.hpp"

namespace sculptor {

    class ObjectSelectPopup : public Popup {
    public:

        static ObjectSelectPopup* create(std::function<void(int)> callback) {
            ObjectSelectPopup* n = new ObjectSelectPopup();
			if (n->init(callback)) {
				n->autorelease();
				return n;
			}
			delete n;
			return nullptr;
        }

    private:

        bool init(std::function<void(int)> callback);        
        
        void updateUI();

        void toggleFavouriteObject(int ID);
             
        std::function<void(int)> callback;
        int tab = 0;
        int page = 0;       
        bool setFavourites = false; 
        Label* label;
        CCMenu* mainMenu;
        CCMenu* tabMenu;
        CCMenu* leftColumn;
        CCMenu* rightColumn;
        CCMenuItemSpriteExtra* leftButton = nullptr;
        CCMenuItemSpriteExtra* rightButton = nullptr;

        static constexpr CCSize size = {300, 200};
        static constexpr CCSize itemSize = {25, 25};
        static constexpr float tabColumnWidth = 58;
        static constexpr float arrowColumnWidth = 18;
        static constexpr float rowHeight = 18;
        static constexpr int itemsPerPage = 56;
        
        

    };

}