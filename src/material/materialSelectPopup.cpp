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

        auto bg = BlurBase::create(size);
        m_mainLayer->addChildAtPosition(bg, Anchor::Center);
        bg->setLayout(SimpleColumnLayout::create());

        bg->addChild(roundedRectWithLabel({size.width, labelHeight}, "Add Material"));
        auto scroll = MaterialScroll::create({size.width, size.height - labelHeight}, rowHeight);
        scroll->setContent(
            manager()->getMaterials(), 
            [&](Material* material) {
                callback(material);
                onClose(nullptr);
            }, 
            [&]() {
                //TODO
            }
        );
        bg->addChild(scroll);

        bg->updateLayout();

        return true;
    }


}