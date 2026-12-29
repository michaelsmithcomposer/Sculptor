#pragma once
#include "lib/utilities.hpp"
#include "lib/ui.hpp"
#include "material/material.hpp"
#include "material/materialInstance.hpp"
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

        void setContent(vector<string> names, vector<CCNode*> thumbnails, std::function<void(int)> callback, std::function<void()> addCallback = nullptr, optional<int> selection = nullopt) {
            int count = names.size();            
            CCSize innerSize = {size.width, rowHeight * (addCallback ? count + 1 : count)};              
            setInnerContentSize(innerSize);
            menu->setContentSize(innerSize);
            menu->removeAllChildren();
            
            for (int i = 0; i < count; i++) {   
                auto row = CCMenu::create();
                row->setContentSize({size.width, rowHeight});
                row->setLayout(SimpleRowLayout::create()->setMainAxisScaling(AxisScaling::Scale)->setCrossAxisScaling(AxisScaling::Scale)->setMinRelativeScale(nullopt)->setGap(2)->setPadding(Padding::horizontal(2)));       

                auto color = (selection.has_value() && i == *selection) ? Colors::selection : Colors::dark;
                Base* base = Base::create({size.width, rowHeight}, color)->with(Label::create(names[i].c_str(), "chatFont.fnt"));                
                row->addChild(CCMenuItemExt::createSpriteExtra(base, [callback, i](auto) { callback(i); }));
                
                if (thumbnails[i]) row->addChild(thumbnails[i]);
                row->updateLayout();    

                menu->addChild(row);                         
            }
            if (addCallback) {
                menu->addChild(CCMenuItemExt::createSpriteExtra(
                    Base::create({rowHeight, rowHeight}, Colors::dark)->with(Label::create("+", "chatFont.fnt")), 
                    [addCallback](auto) { addCallback(); }
                ));
            }            
            menu->updateLayout();       
            getContentLayer()->updateLayout();     
        }
        void setContent(vector<Material*> materials, std::function<void(Material*)> callback, std::function<void()> addCallback = nullptr) {
            vector<string> names;
            vector<CCNode*> thumbnails;
            for (const auto& material : materials) {
                names.push_back(material->name());
                thumbnails.push_back(material->thumbnail());
            }
            setContent(names, thumbnails, [callback, materials](int i) { callback(materials[i]); }, addCallback, nullopt);
        }
        void setContent(vector<MaterialInstance*> materialInstances, std::function<void(MaterialInstance*)> callback, std::function<void()> addCallback = nullptr, MaterialInstance* selection = nullptr) {
            vector<string> names;
            vector<CCNode*> thumbnails;
            optional<int> selectionIndex = nullopt;
            for (int i = 0; i < materialInstances.size(); i++) {
                auto instance = materialInstances[i];
                names.push_back(instance->material->name());
                thumbnails.push_back(instance->material->thumbnail());
                if (selection == instance) selectionIndex = i;
            }
            setContent(names, thumbnails, [callback, materialInstances](int i) { callback(materialInstances[i]); }, addCallback, selectionIndex);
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