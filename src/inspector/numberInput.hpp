#pragma once
#include "lib/utilities.hpp"

namespace sculptor {

    class NumberInput : public TextInput {
    public:

        static NumberInput* create(CCSize size, float value, int leadingDigits, int trailingDigits, optional<float> min = nullopt, optional<float> max = nullopt) {
            NumberInput* n = new NumberInput();
			if (n->init(size, value, leadingDigits, trailingDigits, min, max)) {
				n->autorelease();
				return n;
			}
			delete n;
			return nullptr;
        }

        void setValue(float value);
        float getValue();

        void setEditCallback(std::function<void(float)> callback) { this->editCallback = callback; }

    private:

        bool init(CCSize size, float value, int leadingDigits, int trailingDigits, optional<float> min, optional<float> max);
        void update(float dt) override;
        bool scrollWheel(float y, float x) override;

        string formatValue(float value);
        void updateString();        
        
        void setCharacterColor(int i, ccColor4B);

        float defaultValue;
        float min;
        float max;
        int leadingDigits;
        int trailingDigits;
        optional<size_t> focusIndex;
        std::function<void(float)> editCallback; 


    };



}