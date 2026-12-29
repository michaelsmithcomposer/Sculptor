#pragma once
#include "lib/utilities.hpp"
#include "lib/ui.hpp"
#include "lang/types.hpp"

namespace sculptor {

    using namespace lang;

    class NumberInput;
    class ObjectSelectPopup;

    class ValueInput : public CCNode  {
    public:   
    
        static ValueInput* fromInput(Input input);        
        
        ~ValueInput() = default;
        virtual void setValue(Value value) = 0;
        virtual Value getValue() = 0;    
        
        void setEditCallback(std::function<void(Input)> callback) { this->editCallback = callback; }      
        virtual vector<NineSlice*> getBases(float width);
    
    protected:

        bool init(CCSize innerSize, Input input) {
            if (!CCNode::init()) return false;
            scheduleUpdate();

            this->input = input;
            
            bool label = !input.name.empty();
            setContentSize(label ? innerSize + CCSize{0, topLabelSize.height} : innerSize);    
            if (label) {                           
                auto labelNode = sizedLabel({innerSize.width, topLabelSize.height}, input.name);       
                labelNode->setAnchorPoint({0.5, 1}); 
                addChildAtPosition(labelNode, Anchor::Top);                   
            } 
            contentNode = CCNode::create();
            contentNode->setContentSize(innerSize);
            contentNode->setAnchorPoint({0.5, 0});
            addChildAtPosition(contentNode, Anchor::Bottom);                          

            return true;
        }
        void update(float dt) {
            auto now = std::chrono::steady_clock::now();
            if (dirty && now - lastEditTime >= editTime) {
                dirty = false;
                if (editCallback) {                    
                    editCallback(input);   
                }     
            }     
        }
        void onEdit() {
            input.value = getValue();
            lastEditTime = std::chrono::steady_clock::now();
            dirty = true;
        }

        void setSize(CCSize size) {
            setContentSize(input.name.empty() ? size : size + CCSize{0, topLabelSize.height});           
            contentNode->setContentSize(size);
            contentNode->updateLayout();
            updateLayout();                   
        }

        CCMenu* createRow(CCSize size, string label, vector<CCNode*> items) {
            CCMenu* node = CCMenu::create();
            node->setContentSize(size);          
            node->setLayout(SimpleRowLayout::create()->setMainAxisAlignment(MainAxisAlignment::Start)->setMainAxisScaling(AxisScaling::ScaleDown)->setCrossAxisScaling(AxisScaling::ScaleDown)->setMinRelativeScale(nullopt));            
            node->addChild(sizedLabel(sideLabelSize, label, MainAxisAlignment::End));    
            for (const auto& item : items) {
                node->addChild(item);
            }            
            node->updateLayout();      
            return node;
        }

        Input input;

        Label* label;
        NineSlice* base;
        CCNode* contentNode;

        std::function<void(Input)> editCallback;       
        std::chrono::steady_clock::time_point lastEditTime;
        bool dirty = true;

        static constexpr CCSize topLabelSize = {32, 11};
        static constexpr CCSize sideLabelSize = {15, 7};
        static constexpr CCSize unitSize = {32, 18};         
        static constexpr std::chrono::steady_clock::duration editTime = std::chrono::milliseconds(300);        
    };

    class FloatInput : public ValueInput {
    public:
        static FloatInput* create(Input input) {
            FloatInput* n = new FloatInput();
			if (n->init(input)) {
				n->autorelease();
				return n;
			}
			delete n;
			return nullptr;
        }
    private:
        bool init(Input input);
        void setValue(Value value) override;
        Value getValue() override;

        NumberInput* numberInput;
    };

    class BoolInput : public ValueInput {
        public:
            static BoolInput* create(Input input) {
                BoolInput* n = new BoolInput();
                if (n->init(input)) {
                    n->autorelease();
                    return n;
                }
                delete n;
                return nullptr;
            }
        private:
            bool init(Input input);
            void setValue(Value value) override;
            Value getValue() override;
    
            CCMenuItemToggler* toggler;
        };

    class PointInput : public ValueInput {
    public:
        static PointInput* create(Input input) {
            PointInput* n = new PointInput();
            if (n->init(input)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }
    private:
        bool init(Input input);
        void setValue(Value value) override;
        Value getValue() override;

        NumberInput* xInput;
        NumberInput* yInput;
    };

    class LineInput : public ValueInput {
    public:
        static LineInput* create(Input input) {
            LineInput* n = new LineInput();
            if (n->init(input)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }
    private:
        bool init(Input input);
        void setValue(Value value) override;
        Value getValue() override;

        NumberInput* axInput;
        NumberInput* ayInput;
        NumberInput* bxInput;
        NumberInput* byInput;      
    };

    class TriangleInput : public ValueInput {
    public:
        static TriangleInput* create(Input input) {
            TriangleInput* n = new TriangleInput();
            if (n->init(input)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }
    private:
        bool init(Input input);
        void setValue(Value value) override;
        Value getValue() override;

        NumberInput* axInput;
        NumberInput* ayInput;
        NumberInput* bxInput;
        NumberInput* byInput;
        NumberInput* cxInput;
        NumberInput* cyInput;        
    };

    class BoxInput : public ValueInput {
    public:
        static BoxInput* create(Input input) {
            BoxInput* n = new BoxInput();
            if (n->init(input)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }
    private:
        bool init(Input input);
        void setValue(Value value) override;
        Value getValue() override;

        NumberInput* axInput;
        NumberInput* ayInput;
        NumberInput* bxInput;
        NumberInput* byInput;
        NumberInput* widthInput;               
    };

    class TransformInput : public ValueInput {
    public:
        static TransformInput* create(Input input) {
            TransformInput* n = new TransformInput();
            if (n->init(input)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }
    private:
        bool init(Input input);
        void setValue(Value value) override;
        Value getValue() override;

        NumberInput* pxInput;
        NumberInput* pyInput;
        NumberInput* rxInput;
        NumberInput* ryInput;
        NumberInput* sxInput;
        NumberInput* syInput;      
        CCMenuItemToggler* xToggler;  
        CCMenuItemToggler* yToggler;
    };

    class ObjectIdInput : public ValueInput {
    public:
        static ObjectIdInput* create(Input input) {
            ObjectIdInput* n = new ObjectIdInput();
            if (n->init(input)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }
    private:
        bool init(Input input);
        void setValue(Value value) override;
        Value getValue() override;

        CCMenu* menu;
        CCMenuItemSpriteExtra* button;
        ObjectSelectPopup* popup;
        int value;
    };

    class ColorChannelInput : public ValueInput {
    public:
        static ColorChannelInput* create(Input input) {
            ColorChannelInput* n = new ColorChannelInput();
            if (n->init(input)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }
    private:
        bool init(Input input);
        void setValue(Value value) override;
        Value getValue() override;

        NumberInput* numberInput;
    };

    class ColorInput : public ValueInput {
    public:
        static ColorInput* create(Input input) {
            ColorInput* n = new ColorInput();
            if (n->init(input)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }
    private:
        bool init(Input input);
        void setValue(Value value) override;
        Value getValue() override;

        CCMenu* menu;
        CCMenuItemSpriteExtra* button;
        ColorPickPopup* popup;
        ccColor3B value;
    };

    class HsvInput : public ValueInput {
    public:
        static HsvInput* create(Input input) {
            HsvInput* n = new HsvInput();
            if (n->init(input)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }
    private:
        bool init(Input input);
        void setValue(Value value) override;
        Value getValue() override;

        NumberInput* hInput;
        NumberInput* sInput;
        NumberInput* vInput;       
        CCMenuItemToggler* absSToggler;  
        CCMenuItemToggler* absVToggler;
    };



}