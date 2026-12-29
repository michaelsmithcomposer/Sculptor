#include "textInputExt.hpp"

namespace sculptor {

    bool TextInputExt::init(CCSize size, std::function<void(string)> callback) {
        if (!TextInput::initWithSize(size, "", "iosevka.fnt"_spr, true)) return false;

        setWrap(false);
        setFontScale(1);   
        setCaretWidth(0.5);
        getBGSprite()->setOpacity(0);

        setCallback([this, callback](auto) { 
            char c = lastCharacter();
            int i = getCursorPos();           

            // TODO - Fix brace completion

            // if (closedBrace && closedBrace == c) {
            //     removeCharacter(i);                               
            // }

            // char brace = closingBrace(c);
            // if (brace) {
            //     closedBrace = brace;
            //     insertCharacter(i, brace);
            // } else {
            //     closedBrace = '\0';
            // }             
            
            callback(getString());            
        });          

        keyboardEventListener = KeyboardInputEvent().listen([this](KeyboardInputData& data) {           
            if (!(data.action == KeyboardInputData::Action::Press) && !(data.action == KeyboardInputData::Action::Repeat)) return;
            if (data.key == KEY_Tab) onTab();
            if (data.key == KEY_Backspace) onBackspace();
        });

        return true;
    }


    char TextInputExt::lastCharacter() {
        int i = getCursorPos();
        if (i <= getString().size()) return getString()[i - 1];
        return '\0';
    }
    int TextInputExt::lineStart(int i) {
        return i == 0 ? 0 : getString().rfind('\n', i - 1) + 1; 
    }
    vector<int> TextInputExt::lineStarts(int start, int end) {
        vector<int> result;
        for (int i = start; i < end; i++) {
            int s = lineStart(i);
            if (!std::ranges::contains(result, s)) result.push_back(s);
        }
        return result;
    }
    int TextInputExt::leadingSpaces(int start) {
        string str = getString();
        int i = start;
        while (i < str.size() && str[i] == ' ') i++;
        return i - start;
    }
    bool TextInputExt::onlySpacesBefore(int i) {
        string str = getString();
        int start = lineStart(i);
        for (int j = start; j < i; j++) {
            if (str[j] != ' ') return false;
        }
        return true;
    }
    void TextInputExt::insertCharacter(int i, char c) {
        int p = getCursorPos();
        string str = getString();
        str.insert(str.begin() + i, c);
        setString(str);
        setCursorPos(p);
    }
    void TextInputExt::removeCharacter(int i) {
        int p = getCursorPos();
        string str = getString();
        str.erase(str.begin() + i);
        setString(str);
        setCursorPos(p);
    }

    char TextInputExt::closingBrace(char c) {
        if (c == '(') return ')';
        if (c == '[') return ']';
        if (c == '{') return '}';
        return '\0';
    }

    void TextInputExt::onTab() {
        const string& str = getString();
        int i = getCursorPos();        
        int ls = lineStart(i);  
        int count = tabWidth - (i - ls) % tabWidth;
        for (int _ = 0; _ < count; _++) {
            this->insertCharacter(i, ' ');
        }
        setCursorPos(i + count);
    }
    void TextInputExt::onBackspace() {
        int i = getCursorPos();
        if (onlySpacesBefore(i) && getSelectedText().empty()) {
            int leading = leadingSpaces(lineStart(i));
            if (leading > 0) {
                int count = leading % tabWidth;
                if (count == 0) count = tabWidth;
                count--;  
                string str = getString();
                str.erase(i - count, count);
                setString(str);
                setCursorPos(i - count);               
            } 
        }          
    }

}