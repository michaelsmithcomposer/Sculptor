#pragma once
#include "lib/utilities.hpp"
#include "lib/shader.hpp"
#include "textInputExt.hpp"

#include "lang/runtime/runtime.hpp"
#include "lang/runtime/functions.hpp"

namespace sculptor {

    class MaterialInstance;
    class ErrorRect;

    class ScriptInput : public CCNode {
    public:

        static ScriptInput* create(MaterialInstance* material) {
            ScriptInput* n = new ScriptInput();
			if (n->init(material)) {
				n->autorelease();
				return n;
			}
			delete n;
			return nullptr;
        }        

    private:

        bool init(MaterialInstance* material);
        void update(float dt);

        void display();        
        
        const lang::Error& bestError(lang::Errors& errors);
      
        MaterialInstance* material;

        TextInputExt* textInput;
        CCDrawNode* drawNode;
        NineSlice* debugRect;
        Label* debugLabel;          
       

        std::chrono::steady_clock::time_point lastEditTime; 
        bool editDirty = true;   
        bool parseDirty = true;

        static constexpr float width = 200;
        static constexpr float debugHeight = 12;
        static constexpr float padding = 4;      
        static constexpr std::chrono::steady_clock::duration editTime = std::chrono::milliseconds(300);  

    };

    class ErrorRect : public ShaderNode {
    public:

        static ErrorRect* create(CCPoint position, CCSize size) {
            ErrorRect* n = new ErrorRect();
			if (n->init(position, size)) {
				n->autorelease();
				return n;
			}
			delete n;
			return nullptr;
        }

    private:

        bool init(CCPoint position, CCSize size);
        void update(float dt);

    };

}