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
		
		void setTexture(CCTexture2D* texture) {
			this->texture = texture;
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
			if (texture) ccGLBindTexture2D(texture->getName());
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
		Ref<CCTexture2D> texture;

	};

    

	inline const char* defaultVert = R"(
		attribute vec4 position;
		attribute vec2 texcoord;

		varying vec2 uv;

		void main() {
			gl_Position = CC_MVPMatrix * position;
			uv = texcoord;
		}
	)";

	inline const char* fragHeader = R"(
		#ifdef GL_ES
		precision mediump float;
		#endif
			
		varying vec2 uv;	
	)";

	inline const char* fragFunctions = R"(
		float noise(vec2 p) {
			return fract(52.9829189 * fract(dot(p, vec2(0.06711056, 0.00583715))));
		}
	)";   
	
	inline void createShader(std::string name, std::string vertex, std::string fragment) {
		auto shader = new CCGLProgram();
		shader->initWithVertexShaderByteArray(vertex.c_str(), (std::string(fragHeader) + std::string(fragFunctions) + fragment).c_str());
		shader->addAttribute("position", kCCVertexAttrib_Position);
		shader->addAttribute("texcoord", kCCVertexAttrib_TexCoords);
		shader->addAttribute("color", kCCVertexAttrib_Color);
		shader->link();
		shader->updateUniforms();

		CCShaderCache::sharedShaderCache()->addProgram(shader, name.c_str());
		shader->release();
	}

	inline const char* defaultFrag = R"(			
		void main() {	
			gl_FragColor = vec4(uv.x, uv.y, 0.0, 1.0);
		}
	)";

    inline const char* roundedRectFrag = R"(	
		uniform vec2 size;		
		uniform float radius;
		uniform vec4 color;							
			
		void main() {	
			vec2 pos = uv * size;				

			vec2 nearest = clamp(pos, vec2(radius), size - vec2(radius));
			float d = distance(pos, nearest);			

			if (d > radius) { discard; }			

			gl_FragColor = color;
		}
	)";	

	inline const char* roundedTextureFrag = R"(	
		uniform sampler2D CC_Texture0;
		uniform vec2 size;		
		uniform float radius;
		uniform vec4 color;					
			
		void main() {	
			vec2 pos = uv * size;		
			vec2 nearest = clamp(pos, vec2(radius), size - vec2(radius));
			float d = distance(pos, nearest);	
			float mask = smoothstep(radius + 0.2, radius, d);	
			vec4 t = texture2D(CC_Texture0, uv);
			gl_FragColor = vec4(mix(t.rgb, color.rgb, color.a), mask);			
		}
	)";	

	inline const char* errorWaveFrag = R"(		
		uniform vec2 size;					
		uniform vec4 color;						
			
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

	inline const char* directionalBlurFrag = R"(
		uniform sampler2D CC_Texture0;
		uniform vec2 direction;		
		uniform float distortion;				

		const float OFFSETS[6] = float[6](
			-4.378621204796657,
			-2.431625915613778,
			-0.4862426846689485,
			1.4588111840004858,
			3.4048471718931532,
			5.0
		);
		
		const float WEIGHTS[6] = float[6](
			0.09461172151436463,
			0.20023097066826712,
			0.2760751120037518,
			0.24804559825032563,
			0.14521459357563646,
			0.035822003987654526
		);
			
		void main() {
			vec4 sum = vec4(0.0);
			vec2 n = vec2(noise(gl_FragCoord.xy), noise(gl_FragCoord.yx + 17.0)) - 0.5;
			for (int i = 0; i < 6; i++) {
				sum += texture2D(CC_Texture0, uv + n * distortion + direction * OFFSETS[i]) * WEIGHTS[i];
			}
			gl_FragColor = sum;
		}
	)";	


}