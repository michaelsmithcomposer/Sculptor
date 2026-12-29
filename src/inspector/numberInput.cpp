#include "numberInput.hpp"

namespace sculptor {

    void NumberInput::setValue(float value) {
        setString(formatValue(value));
        if (editCallback) editCallback(value);
    }
    float NumberInput::getValue() {
        std::string_view s = getString();        
        if (s.starts_with(' ')) s.remove_prefix(1);
        auto result = numFromString<float>(s);
        if (result.isOk()) {            
            float value = result.unwrap();     
            return clamp(value, min, max);       
        } else {           
            return defaultValue;
        }
    }

    bool NumberInput::init(CCSize size, float value, int leadingDigits, int trailingDigits, optional<float> min, optional<float> max) {
        if (!TextInput::initWithSize(size, "-", "bigFont.fnt", false)) return false;
        scheduleUpdate();

        defaultValue = value;      
        this->leadingDigits = leadingDigits;
        this->trailingDigits = trailingDigits;
        float m = std::pow(10, leadingDigits) - std::pow(10, -trailingDigits);
        this->min = min ? *min : -m;
        this->max = max ? *max : m;              

        setNumericMode(true);
        setPadding({0, 0});
        setCommonFilter(CommonFilter::Float);
        setEnterCallback([this](auto) { updateString(); });       
        setFocusCallback([this](auto) { updateString(); });

        setValue(defaultValue);
        return true;
    }
    void NumberInput::update(float dt) {        
        Label* label = getContentLabel();            
        focusIndex = label->getCodepointAt(label->convertToNodeSpace(getMousePos()));
        string s = getString(); 
        size_t dot = s.find('.');    
        size_t sep = (trailingDigits > 0) ? dot : s.size();   
        for (int i = 0; i < s.size(); i++) {
            setCharacterColor(i, ccc4(255, 255, 255, 255));
        }       
        auto gray = ccc4(101, 101, 101, 255);
        for (int i = 1; i < sep - 1; i++) {
            if (s[i] == '0') setCharacterColor(i, gray);
            else break;
        }       
        if (trailingDigits > 0) {
            for (size_t i = s.size() - 1; i >= dot; i--) {
                if (s[i] == '0' || s[i] == '.') setCharacterColor(i, gray);
                else break;
            }
        } 
        if (focusIndex) setCharacterColor(*focusIndex, ccc4(169, 228, 255, 255));        
    }
    bool NumberInput::scrollWheel(float y, float x) {
        if (!focusIndex) return false;        
        int i = *focusIndex;
        if (i == 0 || i == leadingDigits + 1 ) return false;
        int exp = (i <= leadingDigits ) ? (leadingDigits - i) : -(i - leadingDigits - 1);        
        float value = getValue();
        value += sign(-y) * std::pow(10, exp);
        setValue(clamp(value, min, max));
        return true;
    }   
    string NumberInput::formatValue(float value) {           
        int width = leadingDigits + trailingDigits;
        if (trailingDigits > 0) width++;
        if (value < 0) width++;
        string pad = (value < 0) ? "" : " ";
        return pad + fmt::format("{:0{}.{}f}", value, width, trailingDigits);        
    }
    void NumberInput::updateString() {       
        setValue(getValue());  
    }   
    void NumberInput::setCharacterColor(int i, ccColor4B color) {        
        string s = getString();
        if (s.empty()) return;
        int index = (s[0] == ' ') ? i - 1 : i;
        if (index < 0 || index >= s.size()) return;
        getContentLabel()->setCharColor(index, color);
    }

  



}