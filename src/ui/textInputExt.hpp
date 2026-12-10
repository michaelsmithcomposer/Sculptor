#pragma once
#include "lib/utilities.hpp"

namespace sculptor {

    class TextInputExt : public TextInput {
    public:

        static TextInputExt* create(CCSize size, std::function<void(string)> callback) {
            TextInputExt* n = new TextInputExt();
			if (n->init(size, callback)) {
				n->autorelease();
				return n;
			}
			delete n;
			return nullptr;
        }

    private:

        bool init(CCSize size, std::function<void(string)> callback);
       

        char lastCharacter();
        int lineStart(int i);
        vector<int> lineStarts(int start, int end);
        int leadingSpaces(int start);
        bool onlySpacesBefore(int i);

        void insertCharacter(int i, char c);
        void removeCharacter(int i);

        void onTab();
        void onBackspace();

        char closingBrace(char c);

        char closedBrace = '\0';

        ListenerHandle keyboardEventListener;
        

        static constexpr int tabWidth = 4;
    };

}