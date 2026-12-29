#include "materialSelectPopup.hpp"
#include "materialScroll.hpp"
#include "lib/ui.hpp"
#include "manager.hpp"
#include <alphalaneous.alphas-ui-pack/API.hpp>

namespace sculptor {

    bool MaterialSelectPopup::init(std::function<void(Material*)> callback) {
        if (!Popup::init(size)) return false;

        this->callback = callback;
        m_bgSprite->setVisible(false);       

        auto bg = Base::create(size, Colors::dark);
        m_mainLayer->addChildAtPosition(bg, Anchor::Center);
        bg->contentNode->setLayout(SimpleColumnLayout::create());

        bg->contentNode->addChild(roundedRectWithLabel({size.width, labelHeight}, "Add Material"));
        auto scroll = MaterialScroll::create({size.width, size.height / 2 - labelHeight}, rowHeight);
        scroll->setContent(
            manager()->getMaterials(), 
            [this](Material* material) {
                this->callback(material);
                onClose(nullptr);
            }                        
        );
        bg->contentNode->addChild(scroll);

        bg->contentNode->addChild(roundedRectWithLabel({size.width, labelHeight}, "Add from Template"));
        auto templateScroll = MaterialScroll::create({size.width, size.height / 2 - labelHeight}, rowHeight);
        templateScroll->setContent(
            manager()->getMaterialTemplates(), 
            [this](Material* material) {
                Material* copy = manager()->copyMaterial(material);
                this->callback(copy);
                onClose(nullptr);
            }                        
        );
        bg->contentNode->addChild(templateScroll);

        bg->contentNode->updateLayout();

        return true;
    }


}