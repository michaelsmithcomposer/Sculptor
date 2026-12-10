#pragma once
#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace sculptor {

    using UniformValue = std::variant<float, CCPoint, CCSize, ccColor4B, ccColor4F>;   

    template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
	template<class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

	class ShaderNode : public CCNode {
	public:

		static ShaderNode* create(CCSize size, std::string name) {
			ShaderNode* n = new ShaderNode();
			if (n->init(size, name)) {
				n->autorelease();
				return n;
			}
			delete n;
			return nullptr;
		}

		void setUniform(std::string name, UniformValue value) {
			uniforms[name] = value;
		}		

	protected:

		bool init(CCSize size, std::string name) {
            if (!CCNode::init()) return false;

            setContentSize(size);
            setAnchorPoint({ 0.5, 0.5 });
            shader = CCShaderCache::sharedShaderCache()->programForKey(name.c_str());
            setShaderProgram(shader);
            shader->use();
    
            return true;
        }

		void draw() {
            shader->use();
            for (auto& [name, value] : uniforms) {
                applyUniform(name, value);
            }    
            shader->setUniformsForBuiltins();
            ccGLBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            CCPoint vertices[4] = { {0, 0}, {getContentWidth(), 0}, {0, getContentHeight()}, {getContentWidth(), getContentHeight()} };
            CCPoint uvs[4] = { {0, 0}, {1, 0}, {0, 1}, {1, 1} };
            ccGLEnableVertexAttribs(kCCVertexAttribFlag_Position | kCCVertexAttribFlag_TexCoords);
            glVertexAttribPointer(kCCVertexAttrib_Position, 2, GL_FLOAT, false, 0, vertices);
            glVertexAttribPointer(kCCVertexAttrib_TexCoords, 2, GL_FLOAT, false, 0, uvs);
            glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        }

        void applyUniform(std::string name, UniformValue value) {
			std::visit(overloaded{
				[&](float v) { shader->setUniformLocationWith1f(shader->getUniformLocationForName(name.c_str()), v); },				
				[&](CCPoint v) { shader->setUniformLocationWith2f(shader->getUniformLocationForName(name.c_str()), v.x, v.y); },
				[&](CCSize v) { shader->setUniformLocationWith2f(shader->getUniformLocationForName(name.c_str()), v.width, v.height); },
				[&](ccColor4B v) { auto color = ccc4FFromccc4B(v); shader->setUniformLocationWith4f(shader->getUniformLocationForName(name.c_str()), color.r, color.g, color.b, color.a); },
				[&](ccColor4F v) { shader->setUniformLocationWith4f(shader->getUniformLocationForName(name.c_str()), v.r, v.g, v.b, v.a); },
			}, value);
		}

		CCGLProgram* shader;
		std::unordered_map<std::string, UniformValue> uniforms;

	};

    inline void createShader(std::string name, std::string vertex, std::string fragment) {
		auto shader = new CCGLProgram();
		shader->initWithVertexShaderByteArray(vertex.c_str(), fragment.c_str());
		shader->addAttribute("position", kCCVertexAttrib_Position);
		shader->addAttribute("texcoord", kCCVertexAttrib_TexCoords);
		shader->addAttribute("color", kCCVertexAttrib_Color);
		shader->link();
		shader->updateUniforms();

		CCShaderCache::sharedShaderCache()->addProgram(shader, name.c_str());
		shader->release();
	}

    inline const char* defaultVert = R"(
		attribute vec4 position;
		attribute vec2 texcoord;

		varying vec2 uv;

		void main() {
			gl_Position = CC_MVPMatrix * position;
			uv = texcoord;
		}
	)";

	inline const char* defaultFrag = R"(
		#ifdef GL_ES
		precision mediump float;
		#endif
			
		varying vec2 uv;		
			
		void main() {	
			gl_FragColor = vec4(uv.x, uv.y, 0.0, 1.0);
		}
	)";

    inline const char* roundedRectFrag = R"(
		#ifdef GL_ES
		precision mediump float;
		#endif
		
		uniform vec2 size;		
		uniform float radius;
		uniform vec4 color;		
			
		varying vec2 uv;			
			
		void main() {	
			vec2 pos = uv * size;				

			vec2 nearest = clamp(pos, vec2(radius), size - vec2(radius));
			float d = distance(pos, nearest);			

			if (d > radius) { discard; }			

			gl_FragColor = color;
		}
	)";	

	inline const char* errorWaveFrag = R"(
		#ifdef GL_ES
		precision mediump float;
		#endif
		
		uniform vec2 size;		
		uniform vec2 mouse;		
		uniform vec4 color;		
			
		varying vec2 uv;			
			
		void main() {	
			vec2 pos = uv * size;
			
			float y = (uv.y - 0.5) * 2.1;				
			float l = smoothstep(0.0, 2.0, pos.x);
			float r = smoothstep(size.x, size.x - 2.0, pos.x);
			float d = 0.4 * l * r;
			float a = smoothstep(d + 0.4, d, distance(sin(pos.x * 1.5), y));

			gl_FragColor = vec4(color.xyz, a);
		}
	)";	


}