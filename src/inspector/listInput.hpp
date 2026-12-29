#pragma once
#include "lib/utilities.hpp"
#include "inspector/valueInput.hpp"

namespace sculptor {

    class ListInput : public ValueInput {
    public:
        static ListInput* create(Input input) {
            ListInput* n = new ListInput();
            if (n->init(input)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }

        vector<NineSlice*> getBases(float width) override;
    private:
        bool init(Input input);
        void setValue(Value value) override;
        Value getValue() override;  
        List getList();

        CCNode* createElementUI(int i);
        void remove(int i);
        void append();
        void moveBack(int i);
        void moveForward(int i);     

        CCNode* uiColumn;
        CCNode* contentColumn;
        
        vector<ValueInput*> valueInputs;
    };

    

}