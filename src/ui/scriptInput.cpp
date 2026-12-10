#include "scriptInput.hpp"
#include "lib/ui/ui.hpp"



namespace sculptor {

    void ScriptInput::evaluate() {       
        errors.clear();
        auto runtime = lang::Runtime {};
        auto result = runtime.executeBlock(textInput->getString());
        if (result.isOk()) {
            this->log = runtime.getLog(); 
            objects = runtime.objects;             
        } else {
            this->log = "";
            errors = result.unwrapErr();                 
        }
    }

    bool ScriptInput::init() {
        if (!CCNode::init()) return false;
        scheduleUpdate();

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
            this->source = source;
            this->lastEditTime = std::chrono::steady_clock::now();
            this->dirty = true;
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

        return true;
    }

    void ScriptInput::update(float dt) {
        auto now = std::chrono::steady_clock::now();
        if (dirty && now - lastEditTime >= editTime) {
            dirty = false;
            evaluate();
            display();
        }          
        if (!errors.empty()) debugLabel->setString(bestError().getMessage().c_str());    
    }

    void ScriptInput::display() {
        drawNode->clear();
        drawNode->removeAllChildren();
        if (errors.empty()) {
            if (!log.empty()) {
                debugRect->setColor(ccc3BFromccc4F(Colors::logLight));
                debugLabel->setColor(ccc3BFromccc4F(Colors::logDark));
                debugLabel->setString(log.c_str());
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
                auto [start, end] = error.indices(textInput->getString());
                for (auto rect : label->getRangeRects(start, end)) {
                    auto o = drawNode->convertToNodeSpace(label->convertToWorldSpace(rect.origin));
                    auto errorRect = ErrorRect::create({o.x, o.y - 1}, {rect.size.width, 1.75});
                    drawNode->addChild(errorRect);                                   
                }                            
            }          
            
            
        }
    }
    const lang::Error& ScriptInput::bestError() {
        Label* label = textInput->getContentLabel();
        auto mouse = label->getCodepointAt(label->convertToNodeSpace(getMousePos()));
        int i = textInput->getCursorPos();   
        for (const auto& error : errors) {
            auto [start, end] = error.indices(textInput->getString());            
            if (mouse && *mouse >= start && *mouse <= end) {
                return error;
            }
        }
        for (const auto& error : errors) {
            auto [start, end] = error.indices(textInput->getString());            
            if (i >= start && i <= end) {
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
        setUniform("mouse", getMousePos() - getPosition()); 
        setUniform("color", Colors::error);
    }


}