#pragma once
#include "lib/utilities.hpp"
#include "lib/ui.hpp"
#include "material/material.hpp"
#include <alphalaneous.alphas-ui-pack/API.hpp>

namespace sculptor {

    class MaterialScroll : public alpha::ui::AdvancedScrollLayer {
    public:

        static MaterialScroll* create(CCSize size, float rowHeight) {
            MaterialScroll* n = new MaterialScroll();
            if (n->init(size, rowHeight)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }

        void setContent(vector<Material*> materials, std::function<void(Material*)> callback, std::function<void()> addCallback, Material* selection = nullptr) {
            CCSize innerSize = {size.width, rowHeight * (materials.size() + 1)};              
            setInnerContentSize(innerSize);
            menu->setContentSize(innerSize);
            menu->removeAllChildren();
            
            for (const auto& material : materials) {   
                auto row = CCNode::create();
                row->setContentSize({size.width, rowHeight});
                row->setLayout(SimpleRowLayout::create()->setCrossAxisScaling(AxisScaling::Scale)->setMinRelativeScale(nullopt));       

                Base* base = Base::create({size.width, rowHeight}, Colors::dark)->with(Label::create(material->name().c_str(), "chatFont.fnt"));
                if (selection && material != selection) base->setOpacity(50); 
                row->addChild(CCMenuItemExt::createSpriteExtra(base, [&](auto) { callback(material); }));

                auto thumb = material->thumbnail();
                if (thumb) row->addChild(thumb);
                row->updateLayout();    

                menu->addChild(row);                         
            }
            menu->addChild(CCMenuItemExt::createSpriteExtra(
                Base::create({rowHeight, rowHeight}, Colors::dark)->with(Label::create("+", "chatFont.fnt")), 
                [&](auto) { addCallback(); }
            ));
            menu->updateLayout();            
        }

    private:

        bool init(CCSize size, float rowHeight) {
            if (!alpha::ui::AdvancedScrollLayer::init(size, nullptr)) return false;

            this->size = size;
            this->rowHeight = rowHeight;
            menu = CCMenu::create();
            menu->setContentSize(size);
            menu->setLayout(SimpleColumnLayout::create()->setMainAxisAlignment(MainAxisAlignment::End));
            getContentLayer()->addChildAtPosition(menu, Anchor::Center);

            return true;
        }

        CCSize size;
        float rowHeight;
        CCMenu* menu;
    };

}