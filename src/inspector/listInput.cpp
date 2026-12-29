#include "listInput.hpp"

namespace sculptor {

    using namespace lang;
    
    bool ListInput::init(Input input) {  
        if (!ValueInput::init(unitSize, input)) return false;        

        contentNode->setLayout(SimpleRowLayout::create());
        uiColumn = CCNode::create();     
        uiColumn->setLayout(SimpleColumnLayout::create()->setMainAxisAlignment(MainAxisAlignment::Start));   
        contentNode->addChild(uiColumn);
        contentColumn = CCNode::create();
        contentColumn->setLayout(SimpleColumnLayout::create()->setMainAxisAlignment(MainAxisAlignment::Start));
        contentNode->addChild(contentColumn);
        
        setValue(input.value);

        contentNode->updateLayout();

        return true;
    }

    vector<NineSlice*> ListInput::getBases(float width) {
        vector<NineSlice*> result = {roundedRect({width, topLabelSize.height})};
        for (const auto& node : CCArrayExt<CCNode*>(contentColumn->getChildren())) {
            result.push_back(roundedRect({width, node->getScaledContentHeight()}));
        }
        return result;
    } 
    
    void ListInput::setValue(Value value) {
        valueInputs.clear();
        contentColumn->removeAllChildren();

        List list = as<List>(value).unwrap();          
        float height = unitSize.height;
        for (const auto& element : list.elements) {
            ValueInput* v = ValueInput::fromInput(Input{"", element, input.leadingDigits, input.trailingDigits, input.valueStart, input.valueEnd});
            v->setEditCallback([&](auto) { this->onEdit(); });
            height += v->getContentHeight();
            valueInputs.push_back(v);
        }
        
        contentColumn->setContentSize({unitSize.width * 2, height});
        uiColumn->setContentSize({unitSize.width, height});        
        setSize({unitSize.width * 3, height});     
        
        for (const auto& v : valueInputs) {
            contentColumn->addChild(v);
        }
        contentColumn->addChild(createMenuWithButton({unitSize.height, unitSize.height}, Base::create({unitSize.height, unitSize.height})->with(CCSprite::create("plus.png"_spr)), [&](auto) { this->append(); }));
        contentColumn->updateLayout();      
        
        if (valueInputs.size() != uiColumn->getChildrenCount()) {
            uiColumn->removeAllChildren();
            for (int i = 0; i < valueInputs.size(); i++) {
                uiColumn->addChild(createElementUI(i));
            }
            uiColumn->updateLayout();
        }

        
    }
    Value ListInput::getValue() {
        List list;
        for (const auto& v : valueInputs) {
            list.elements.push_back(v->getValue());
        }
        return list;
    }
    List ListInput::getList() {
        return as<List>(getValue()).unwrap();
    }

    CCNode* ListInput::createElementUI(int i) {
        float h = valueInputs[i]->getContentHeight();

        CCNode* node = CCNode::create();
        node->setContentSize({unitSize.width, h});
        node->setLayout(SimpleRowLayout::create());

        CCMenu* l = CCMenu::create();
        l->setContentSize({unitSize.width / 2, h});
        node->addChild(l);

        CCMenu* r = CCMenu::create();
        r->setContentSize({unitSize.width / 2, h});
        r->setLayout(SimpleColumnLayout::create()->setMainAxisScaling(AxisScaling::Scale)->setCrossAxisScaling(AxisScaling::Scale)->setMinRelativeScale(nullopt));
        node->addChild(r);
        node->updateLayout();        

        l->addChildAtPosition(CCMenuItemExt::createSpriteExtra(Base::create(l->getContentSize())->with(CCSprite::create("trash.png"_spr)), [this, i](auto){ this->remove(i); }), Anchor::Center);
        r->addChild(CCMenuItemExt::createSpriteExtraWithFrameName("edit_upBtn_001.png", 1, [this, i](auto){ this->moveForward(i); }));
        r->addChild(CCMenuItemExt::createSpriteExtraWithFrameName("edit_downBtn_001.png", 1, [this, i](auto){ this->moveBack(i); }));
        r->updateLayout();

        return node;
    }
    void ListInput::remove(int i) {
        List list = getList();
        list.elements.erase(list.elements.begin() + i);
        setValue(list);
    }
    void ListInput::append() {
        List list = getList();
        Value value = list.elements.empty() ? 0.f : defaultValue(list.elements.front());
        list.elements.push_back(value);
        setValue(list);
    }
    void ListInput::moveBack(int i) {
        List list = getList();
        if (i < list.elements.size() - 1) {
            std::swap(list.elements[i], list.elements[i + 1]);
        }
        setValue(list);
    }
    void ListInput::moveForward(int i) {
        List list = getList();
        if (i > 0) {
            std::swap(list.elements[i], list.elements[i - 1]);
        }
        setValue(list);
    }

}
