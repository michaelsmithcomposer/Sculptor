#pragma once
#include "lib/utilities.hpp"

namespace sculptor {

    class NumberInput : public TextInput {
    public:

        static NumberInput* create(CCSize size, float value, float min, float max, int precision) {
            NumberInput* n = new NumberInput();
			if (n->init(size, value, min, max, precision)) {
				n->autorelease();
				return n;
			}
			delete n;
			return nullptr;
        }

        float getValue();

    private:

        bool init(CCSize size, float value, float min, float max, int precision);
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
        


    };

}