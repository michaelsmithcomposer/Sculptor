#pragma once
#include "lib/utilities.hpp"

namespace sculptor {

	class Base : public CCNodeRGBA {
	public:

		static Base* create(CCSize size, ccColor4F color = Colors::light) {
			Base* n = new Base();
			if (n->init(size, color)) {
				n->autorelease();
				return n;
			}
			delete n;
			return nullptr;
		}

		Base* with(CCNode* node) {
			contentNode->setLayout(SimpleRowLayout::create()
				->setMainAxisScaling(AxisScaling::Scale)
				->setCrossAxisScaling(AxisScaling::Scale)
				->setMinRelativeScale(nullopt)
				->setPadding(Padding::uniform(4)));	
			contentNode->addChildAtPosition(node, Anchor::Center);
			contentNode->updateLayout();				
			return this;
		}

		CCNodeRGBA* contentNode;

	private:

		bool init(CCSize size, ccColor4F color) {
			if (!CCNodeRGBA::create()) return false;

			setContentSize(size);
			setAnchorPoint({0.5, 0.5});
			setCascadeOpacityEnabled(true);			

			float w = 32.5;
			float i = (23.f / 130.f) * w;
			ccColor4B color4B = ccc4BFromccc4F(color);
			setOpacity(color4B.a);
			base = NineSlice::create("square_base.png"_spr, CCRect{0, 0, w, w}, NineSlice::Insets{i, i, i, i});	
			base->setContentSize(size);
			base->setAnchorPoint({0.5, 0.5});
			base->setCascadeOpacityEnabled(true);
			
			inner = NineSlice::create("square_inner.png"_spr, CCRect{0, 0, w, w}, NineSlice::Insets{i, i, i, i});	
			inner->setContentSize(size);
			inner->setAnchorPoint({0.5, 0.5});
			inner->setColor(ccc3(color4B.r, color4B.g, color4B.b));			
			
			base->addChildAtPosition(inner, Anchor::Center);
			addChildAtPosition(base, Anchor::Center);

			contentNode = CCNodeRGBA::create();
			contentNode->setCascadeOpacityEnabled(true);
			contentNode->setContentSize(size);
			contentNode->setAnchorPoint({0.5, 0.5});
			addChildAtPosition(contentNode, Anchor::Center);			

			return true;			
		}

		NineSlice* base;
		NineSlice* inner;
		
	};

	class BlurBase : public ShaderNode {
	public:

		static BlurBase* create(CCSize size, ccColor4F color = Colors::shadow) {
			BlurBase* n = new BlurBase();
			if (n->init(size, color)) {
				n->autorelease();
				return n;
			}
			delete n;
			return nullptr;
		}

	private:

		bool init(CCSize size, ccColor4F color) {
			if (!ShaderNode::init(size, "roundedTexture")) return false;			

			setUniform("size", size);
			setUniform("radius", 5.75f);
			setUniform("color", color);			

			pass = ShaderNode::create(size * scale, "blur");
			pass->setAnchorPoint({0, 0});	
			
			auto win   = CCDirector::get()->getWinSize();
			auto frame = CCEGLView::get()->getFrameSize();
			int pw = size.width  * frame.width  / win.width;  
			int ph = size.height * frame.height / win.height;
			std::vector<uint8_t> data(pw * ph * 4, 0);
			capture = new CCTexture2D();
			capture->initWithData(data.data(), kCCTexture2DPixelFormat_RGBA8888, pw, ph, CCSize(pw, ph));
			capture->autorelease();
			capture->setAntiAliasTexParameters();

			horizontal = CCRenderTexture::create(size.width * scale, size.height * scale);
			horizontal->getSprite()->getTexture()->setAntiAliasTexParameters();
			vertical = CCRenderTexture::create(size.width * scale, size.height * scale);			
			vertical->getSprite()->getTexture()->setAntiAliasTexParameters();			

			return true;
		}

		void drawPass(CCRenderTexture* destination, CCTexture2D* source, CCPoint direction, float distortion) {
			pass->setTexture(source);
			pass->setUniform("direction", direction);	
			pass->setUniform("distortion", distortion);				 					
			destination->beginWithClear(0, 0, 0, 0);
			pass->visit();
			destination->end();
		}

		void draw() override {
			auto win   = CCDirector::get()->getWinSize();
			auto frame = CCEGLView::get()->getFrameSize();
			float sx = frame.width / win.width;
			float sy = frame.height / win.height;
			CCPoint position = convertToWorldSpace({0, 0});
			CCSize size = convertToWorldSpace({getContentSize().width, getContentSize().height}) - position;					
			
			ccGLBindTexture2D(capture->getName());
			glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 
				position.x * sx, 
				position.y * sy, 
				std::min<int>(size.width * sx, capture->getPixelsWide()), 
				std::min<int>(size.height * sy, capture->getPixelsHigh())
			);

			auto ht = horizontal->getSprite()->getTexture();
			auto vt = vertical->getSprite()->getTexture();
			CCPoint texel = CCPoint{1.f / ht->getPixelsWide(), 1.f / ht->getPixelsHigh()};			

			drawPass(vertical, capture, {texel.x, 0}, 0);
			drawPass(horizontal, vt, {0, texel.y}, 0);
			drawPass(vertical, ht, {texel.x * 0.7f, texel.y * 0.7f}, 0);
			drawPass(horizontal, vt, {texel.x * 0.7f, texel.y * -0.7f}, 0);			

			texture = ht;	
			
			ShaderNode::draw();
		}			

		Ref<ShaderNode> pass;
		Ref<CCTexture2D> capture;
		Ref<CCRenderTexture> horizontal;
		Ref<CCRenderTexture> vertical;
		
		static constexpr float scale = 0.2;		
	};

	inline NineSlice* roundedRect(CCSize size, ccColor4F color = ccc4f(0, 0, 0, 0.33), ZStringView file = "square.png"_spr) {
		float w = 32.5;
		float i = (23.f / 130.f) * w;		
		auto base = NineSlice::create(file, CCRect{0, 0, w, w}, NineSlice::Insets{i, i, i, i});	
		base->setContentSize(size);
		base->setColor(ccc3BFromccc4F(color));
		base->setOpacity(static_cast<GLubyte>(clamp(color.a, 0.f, 1.f) * 255));
		return base;
	}

	inline NineSlice* roundedRectWithLabel(CCSize size, string text, ZStringView font = "chatFont.fnt", ccColor4F color = Colors::shadow, ccColor4F labelColor = Colors::white) {
		auto base = roundedRect(size, color);
		base->setLayout(
			SimpleColumnLayout::create()
			->setCrossAxisScaling(AxisScaling::Scale)
			->setMinRelativeScale(nullopt)
			->setPadding(Padding{0, 1, 0, 2})
		);
		auto label = Label::create(text, font);
		label->setColor(ccc3BFromccc4F(labelColor));
		label->setOpacity(static_cast<GLubyte>(clamp(labelColor.a, 0.f, 1.f) * 255));
		base->addChild(label);
		base->updateLayout();
		return base;
	}

	inline CCNode* sizedLabel(CCSize size, string text, MainAxisAlignment alignment = MainAxisAlignment::Center, ZStringView font = "chatFont.fnt", ccColor4F color = Colors::white) {
		CCNode* node = CCNode::create();
		node->setContentSize(size);   
		node->setLayout(SimpleRowLayout::create()->setMainAxisAlignment(MainAxisAlignment::Center)->setCrossAxisScaling(AxisScaling::Scale)->setMinRelativeScale(nullopt)->setPadding(Padding::horizontal(3)));     
		auto label = Label::create(text, font);
		node->addChild(label);
		node->updateLayout();
		return node;
	}
	

	inline CCMenu* createMenuWithButton(CCSize size, CCNode* sprite, geode::Function<void (CCMenuItemSpriteExtra *)> callback) {
		CCMenu* menu = CCMenu::create();
		menu->setContentSize(size);
		menu->setLayout(SimpleRowLayout::create()->setCrossAxisScaling(AxisScaling::ScaleDown)->setMinRelativeScale(nullopt));	
		menu->addChildAtPosition(CCMenuItemExt::createSpriteExtra(sprite, std::move(callback)), Anchor::Center);
		menu->updateLayout();
		return menu;
	}

	inline CCMenu* createMenuWithToggler(CCSize size, CCNode* onSprite, CCNode* offSprite, geode::Function<void (CCMenuItemToggler*)> callback) {
		CCMenu* menu = CCMenu::create();
		menu->setContentSize(size);		
		menu->setLayout(SimpleRowLayout::create()->setCrossAxisScaling(AxisScaling::ScaleDown)->setMinRelativeScale(nullopt));	
		menu->addChildAtPosition(CCMenuItemExt::createToggler(onSprite, offSprite, std::move(callback)), Anchor::Center);
		menu->updateLayout();
		return menu;
	}

	static vector<int> thumbnailObjects = {1, 467, 1743, 8, 506, 35, 918, 2070, 4401, 3801, 18, 1706, 899};   
	
	inline CCSprite* createObjectSprite(int id) {
        return CCSprite::createWithSpriteFrameName(ObjectToolbox::sharedState()->intKeyToFrame(id));
    }

    inline CCSprite* thumbnailSpriteFromTab(int tab) {
        if (tab >= 0 && tab < thumbnailObjects.size()) {
            return createObjectSprite(thumbnailObjects[tab]);
        } else if (tab == -1) {
			return CCSprite::create("star.png"_spr);
		} else {
			return CCSprite::create();
		}
    }



}