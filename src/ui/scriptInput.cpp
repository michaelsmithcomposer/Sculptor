#include "scriptInput.hpp"
#include "lib/ui.hpp"
#include "material/materialInstance.hpp"
#include "manager.hpp"


namespace sculptor {  

    bool ScriptInput::init(MaterialInstance* material) {
        if (!CCNode::init()) return false;
        scheduleUpdate();

        this->material = material;

        CCSize size = {width, manager()->getContentHeight()};
        setContentSize(size);
        setAnchorPoint({0.5, 0.5});

        auto base = Base::create(size, Colors::page);
        addChildAtPosition(base, Anchor::Center);

        CCNode* inner = CCNode::create();
        inner->setContentSize({size.width - padding * 2, size.height - padding * 2});
        inner->setAnchorPoint({0.5, 0.5});
        inner->setLayout(SimpleColumnLayout::create());
        base->contentNode->addChildAtPosition(inner, Anchor::Center);

        drawNode = CCDrawNode::create();
        drawNode->setBlendFunc({GL_DST_COLOR, GL_ZERO});
        base->contentNode->addChildAtPosition(drawNode, Anchor::Center);

        textInput = TextInputExt::create({size.width, size.height - debugHeight}, [&](string source) {             
            this->lastEditTime = std::chrono::steady_clock::now();
            this->editDirty = true;
            this->drawNode->clear();
        });
        textInput->getBGSprite()->setColor(ccc3BFromccc4F(Colors::page));
        textInput->getBGSprite()->setOpacity(255);
        textInput->setTextColor(ccc4(0, 0, 0, 255));
        textInput->setCaretColor(ccc4(0, 0, 0, 255));        
        inner->addChild(textInput);

        debugRect = roundedRect({size.width, debugHeight}, Colors::page);   
        debugRect->setColor(ccc3BFromccc4F(Colors::page));  
        inner->addChild(debugRect);

        debugLabel = Label::create("iosevka.fnt"_spr);
        debugLabel->setContentSize(debugRect->getContentSize());      
        debugLabel->setLimitLabelWidth(debugRect->getContentWidth() - padding * 3);      
        debugRect->addChildAtPosition(debugLabel, Anchor::Center);

        inner->updateLayout();     
        
        base->contentNode->addChildAtPosition(createMenuWithButton({15, 15}, ButtonSprite::create("X"), [](auto) {}), Anchor::TopRight);

        return true;
    }

    void ScriptInput::update(float dt) {
        auto now = std::chrono::steady_clock::now();
        if (editDirty && now - lastEditTime >= editTime) {
            editDirty = false;
            material->setSource(textInput->getString());            
        }            
        display();      
           
    }

    void ScriptInput::display() {
        drawNode->clear();
        drawNode->removeAllChildren();
        if (GEODE_UNWRAP_EITHER(result, errors, material->scriptResult)) {            
            if (!result.log.empty()) {
                debugRect->setColor(ccc3BFromccc4F(Colors::logLight));
                debugLabel->setColor(ccc3BFromccc4F(Colors::logDark));
                debugLabel->setString(result.formatLog().c_str());
            } else {
                debugRect->setColor(ccc3BFromccc4F(Colors::page));                
                debugLabel->setString("");
            }            
        } else {            
            debugRect->setColor(ccc3BFromccc4F(Colors::errorLight));
            debugLabel->setColor(ccc3BFromccc4F(Colors::errorDark));            

            Label* label = textInput->getContentLabel();
            auto mouse = label->getCodepointAt(label->convertToNodeSpace(getMousePos()));            

            for (const auto& error : errors) {                
                for (auto rect : label->getRangeRects(error.start, error.end)) {
                    auto o = drawNode->convertToNodeSpace(label->convertToWorldSpace(rect.origin));
                    auto errorRect = ErrorRect::create({o.x, o.y - 1}, {rect.size.width, 1.75});                    
                    drawNode->addChild(errorRect);                                   
                }                            
            }              
            debugLabel->setString(bestError(errors).message.c_str());
        }        
    }
    const lang::Error& ScriptInput::bestError(lang::Errors& errors) {
        Label* label = textInput->getContentLabel();
        auto mouse = label->getCodepointAt(label->convertToNodeSpace(getMousePos()));
        int i = textInput->getCursorPos();   
        for (const auto& error : errors) {                        
            if (mouse && *mouse >= error.start && *mouse <= error.end) {
                return error;
            }
        }
        for (const auto& error : errors) {                      
            if (i >= error.start && i <= error.end) {
                return error;
            }
        }
        return errors.front();
    }

    //

    bool ErrorRect::init(CCPoint position, CCSize size) {
        if (!ShaderNode::init(size, "errorWave")) return false;
        scheduleUpdate();
        setAnchorPoint({0, 0});
        setPosition(position);
        setContentSize(size);
        return true;
    }

    void ErrorRect::update(float dt) {
        setUniform("size", getContentSize());               
        setUniform("color", Colors::error);
    }


}