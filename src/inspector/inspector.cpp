#include "inspector.hpp"
#include "lib/ui.hpp"
#include "valueInput.hpp"
#include "material/material.hpp"
#include "material/materialInstance.hpp"

namespace sculptor {

    bool Inspector::init(MaterialInstance* materialInstance) {
        if (!CCNode::init()) return false;

        this->materialInstance = materialInstance;    
        
        setContentSize(size);
        base = BlurBase::create(size);
        addChildAtPosition(base, Anchor::Center);
        base->setLayout(SimpleColumnLayout::create());
        base->addChild(roundedRectWithLabel({size.width, labelHeight}, "Inspector"));

        CCSize contentSize = {size.width, size.height - labelHeight};
        scroll = alpha::ui::AdvancedScrollLayer::create(contentSize);
        scroll->setInnerContentSize(contentSize);        

        base->addChild(scroll);
        base->updateLayout();

        baseNode = CCNode::create();
        baseNode->setContentSize(contentSize);
        baseNode->setLayout(AxisLayout::create(Axis::Column)->setAxisAlignment(AxisAlignment::End)->setGap(0)->setAxisReverse(true)->setAutoGrowAxis(contentSize.height)->setAutoScale(false));        
        contentNode = CCNode::create();
        contentNode->setContentSize(contentSize);
        contentNode->setLayout(SimpleColumnLayout::create()->setMainAxisAlignment(MainAxisAlignment::Start)->setMainAxisScaling(AxisScaling::None));
        contentNode->setAnchorPoint({0, 1});

        scroll->getContentLayer()->addChild(baseNode);
        scroll->getContentLayer()->addChildAtPosition(contentNode, Anchor::TopLeft);       
        
        this->materialInstance->evaluate();
        if (GEODE_UNWRAP_IF_OK(result, this->materialInstance->scriptResult)) {
            for (int i = 0; i < result.inputs.size(); i ++) {
                ValueInput* v = ValueInput::fromInput(result.inputs[i]);     
                v->setEditCallback([&](Input input) {
                    setMaterialInput(input.name, input.value);
                    updateUi();
                });                
                contentNode->addChild(v);
            }
        }
        updateUi();
        

        return true;
    }

    void Inspector::updateUi() {
        contentNode->updateLayout();
        baseNode->removeAllChildren();
        int i = 0;
        for (const auto& node : CCArrayExt<ValueInput>(contentNode->getChildren())) {
            for (const auto& b : node->getBases(size.width)) {
                baseNode->addChild(b);
                if (i % 2 == 0) {
                    b->setOpacity(0);
                } else {
                    b->setOpacity(25);
                }
                i++;
            }
        }
        baseNode->updateLayout();
        scroll->getContentLayer()->setContentHeight(baseNode->getContentHeight());
        scroll->getContentLayer()->updateLayout();
    }

    void Inspector::setMaterialInput(string name, Value value) {       
        materialInstance->evaluate();
        if (GEODE_UNWRAP_IF_OK(result, materialInstance->scriptResult)) {    
            for (auto& input : result.inputs) {
                if (input.name == name) {                   
                    input.value = value;
                    string str = "value: " + valueAsString(value);
                    materialInstance->material->replaceSource(input.valueStart, input.valueEnd - input.valueStart, str);
                    return;
                }
            }              
            string str = fmt::format("\n#input {} {{{}}}\n", name, valueAsString(value));            
            materialInstance->material->insertSource(result.start, str);            
        }
    }

}