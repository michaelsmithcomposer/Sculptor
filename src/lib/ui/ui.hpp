#pragma once
#include "lib/utilities.hpp"

namespace sculptor {

	// class Base : public ShaderNode {
	// public:

	// 	static Base* create(CCSize size, float radius = 5, ccColor4F color = {0, 0, 0, 0.4}) {
	// 		Base* n = new Base();
	// 		if (n->init(size, radius, color)) {
	// 			n->autorelease();
	// 			return n;
	// 		}
	// 		delete n;
	// 		return nullptr;
	// 	}

	// 	Base* withLabel(string text, ZStringView font, optional<float> maxTextHeight = nullopt) {
	// 		float height = maxTextHeight.value_or(getContentWidth());
	// 		Label* label = Label::create(text, font);
	// 		float scaleH = height / label->getContentHeight();
	// 		label->setScale(scaleH);			
	// 		setLayout(
	// 			SimpleRowLayout::create()
	// 			->setMainAxisAlignment(MainAxisAlignment::Center)
	// 			->setCrossAxisAlignment(CrossAxisAlignment::Center)
	// 			->setMainAxisScaling(AxisScaling::ScaleDown)			
	// 			->setCrossAxisScaling(AxisScaling::ScaleDown)
	// 			->setMinRelativeScale(nullopt)
	// 		);
	// 		addChild(label);
	// 		updateLayout();
	// 		return this;	
	// 	}

	// 	void setRadius(float radius) { this->radius = radius; };
	// 	void setColor(ccColor4F color) { this->color = color; };

	// private:

	// 	bool init(CCSize size, float radius, ccColor4F color) {
	// 		if (!ShaderNode::init(size, "roundedRect")) return false;

	// 		scheduleUpdate();
	// 		this->radius = radius;
	// 		this->color = color;			

	// 		return true;
	// 	}
	// 	void update(float dt) {
	// 		CCSize size = getContentSize();
	// 		setUniform("size", size);
	// 		setUniform("radius", radius);
	// 		setUniform("color", color);
	// 	}

	// 	float radius;
	// 	ccColor4F color;

	// };

	class Base : public CCNode {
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

		CCNode* contentNode;

	private:

		bool init(CCSize size, ccColor4F color) {
			if (!CCNode::create()) return false;

			setContentSize(size);
			setAnchorPoint({0.5, 0.5});

			float w = 32.5;
			float i = (23.f / 130.f) * w;
			ccColor4B color4B = ccc4BFromccc4F(color);
			base = NineSlice::create("square_base.png"_spr, CCRect{0, 0, w, w}, NineSlice::Insets{i, i, i, i});	
			base->setContentSize(size);
			base->setAnchorPoint({0.5, 0.5});
			base->setOpacity(color4B.a);
			inner = NineSlice::create("square_inner.png"_spr, CCRect{0, 0, w, w}, NineSlice::Insets{i, i, i, i});	
			inner->setContentSize(size);
			inner->setAnchorPoint({0.5, 0.5});
			inner->setColor(ccc3(color4B.r, color4B.g, color4B.b));
			inner->setOpacity(color4B.a);
			base->addChildAtPosition(inner, Anchor::Center);
			addChildAtPosition(base, Anchor::Center);

			contentNode = CCNode::create();
			contentNode->setContentSize(size);
			contentNode->setAnchorPoint({0.5, 0.5});
			addChildAtPosition(contentNode, Anchor::Center);			

			return true;			
		}

		NineSlice* base;
		NineSlice* inner;
		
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
	
	inline CCSprite* createObjectSprite(int ID) {
        return CCSprite::createWithSpriteFrameName(ObjectToolbox::sharedState()->intKeyToFrame(ID));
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