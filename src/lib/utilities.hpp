#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ObjectIDs.hpp>
#include "objectState.hpp"
#include "shader.hpp"
#include "validObjectIds.hpp"

using namespace geode::prelude;

namespace sculptor {

    using std::string;
    using std::string_view;
    using std::vector;
    using std::pair;
    using std::unordered_map;
    using std::min;
    using std::max;
    using std::unique_ptr;
    using std::shared_ptr;
    using std::optional;
    using std::nullopt;
   

    using CCPoints = std::vector<CCPoint>;

    static constexpr float gdUnit = 30.f;

	static constexpr float PI = M_PI;
	static constexpr float TAU = M_PI * 2;
	static constexpr float HALF_PI = M_PI / 2;    

    namespace Colors {
        static ccColor4F white = ccc4f(1, 1, 1, 1);
        static ccColor4F black = ccc4f(0, 0, 0, 1);
        static ccColor4F light = ccc4f(0.8, 0.8, 0.8, 1.0);
        static ccColor4F dark = ccc4f(0.38, 0.404, 0.451, 1.0);
        static ccColor4F selection = ccc4f(0.812, 0.867, 0.988, 1.0);
        static ccColor4F favourites = ccc4f(1, 0.969, 0.827, 1.0);     
        static ccColor4F shadow = ccc4f(0, 0, 0, 0.44);   
        static ccColor4F page = ccc4f(1, 0.992, 0.98, 1);
        static ccColor4F logLight = ccc4f(0.741, 1, 0.722, 1);
        static ccColor4F logDark = ccc4f(0.231, 0.51, 0.212, 1);
        static ccColor4F error = ccc4f(0.929, 0, 0.216, 1.0);
        static ccColor4F errorLight = ccc4f(1, 0.722, 0.722, 1);
        static ccColor4F errorDark = ccc4f(0.549, 0.255, 0.255, 1);
        static ccColor4F errorHighlight = ccc4f(1, 0.722, 0.722, 0.4);       
    }

    inline uint8_t floatToByte(float f) {
        return static_cast<uint8_t>(clampf(f, 0.f, 1.f) * 255);
    }

    inline CCPoint fromPolar(float radius, float theta) {
        return CCPoint { radius * cos(theta), radius * sin(theta) };
    }

    inline CCSize getGlyphSize(string font) {
        Label* label = Label::create("A", font);
        return label->getContentSize();
    }

    inline ccColor3B ccc3BFromccc4F(ccColor4F color) {
        ccColor4B cb = ccc4BFromccc4F(color);
        return ccc3(cb.r, cb.g, cb.b);
    }

    inline bool ctrlPressed() {
		return CCKeyboardDispatcher::get()->m_bControlPressed;
	}

	inline bool altPressed() {
		return CCKeyboardDispatcher::get()->m_bAltPressed;
	}

	inline bool shiftPressed() {
		return CCKeyboardDispatcher::get()->m_bShiftPressed;
	}

	inline float sign(float a) {
		return a >= 0 ? 1 : -1;
	}

	inline float lerp(float a, float b, float mix) {
		return a + (b - a) * mix;
	}

    inline bool lerp(bool a, bool b, float mix) {
        return mix >= 0.5 ? b : a;
    }

	inline CCPoint lerp(CCPoint a, CCPoint b, float mix) {
		return ccp(lerp(a.x, b.x, mix), lerp(a.y, b.y, mix));
	}

	inline float inverseLerp(float a, float b, float t) {
		return (t - a) / (b - a);
	}

	inline float linearMap(float value, float inMin, float inMax, float outMin, float outMax) {
		return outMin + (value - inMin) * (outMax - outMin) / (inMax - inMin);
	}

	inline float clamp(float value, float a, float b) {
		float min = std::min(a, b);
		float max = std::max(a, b);
		return std::clamp(value, min, max);
	}

	inline CCPoint clamp(CCPoint value, CCRect bounds) {
		float x = clamp(value.x, bounds.getMinX(), bounds.getMaxX());
		float y = clamp(value.y, bounds.getMinY(), bounds.getMaxY());
		return { x, y };
	}

	inline float wrap(float value, float min, float max) {
		float range = max - min;
		return min + std::fmod(std::fmod(value - min, range) + range, range);
	}

    inline float lerpAngle(float a, float b, float mix) {
        float d = std::fmod(b - a, 360.f);  
        if (d > 180.f) {
            d -= 360.f;
        } else if (d < -180.f) {
            d += 360.f;
        }
        return a + d * mix;
    }

	inline bool rectInRect(CCRect a, CCRect b) {
		return (b.containsPoint(a.origin) && b.containsPoint(a.origin + ccp(a.size.width, a.size.height)));
	}

	inline float noiseIndex(int i) {
		int h = i * 374761393 + i * 668265263;
		h = (h ^ (h >> 13)) * 1274126177;
		h = h ^ (h >> 16);
		return static_cast<float>(h & 0x7FFFFFFF) / static_cast<float>(0x7FFFFFFF) * 2.0f - 1.0f;
	}

	inline float sinTime(float time, float frequency, float phase, float amplitude) {
		return sinf(((time * frequency) - phase) * 2.0f * M_PI) * amplitude;
	}

	inline bool isClose(float a, float b, float precision = 0.01) {
		return std::fabs(a - b) < precision;
	}

    inline bool isClose(CCPoint a, CCPoint b, float precision = 0.01) {
        return isClose(a.x, b.x) && isClose(a.y, b.y);
    }

    inline bool isClose(CCAffineTransform a, CCAffineTransform b) {
        float e = 0.0001;
        return isClose(a.a, b.a, e) && isClose(a.b, b.b, e) && isClose(a.c, b.c, e) && isClose(a.d, b.d, e) && isClose(a.tx, b.tx, e) && isClose(a.ty, b.ty, e);
    }

	inline bool rangeContains(float start, float end, float value) {
		float min = std::min(start, end);
		float max = std::max(start, end);
		return ((value > min) || isClose(value, min)) && ((value < max) || (isClose(value, max)));
	}

    inline void linkObjects(vector<Ref<GameObject>> objects) {
        int id = ++LevelEditorLayer::get()->m_lastUsedLinkedID;
		CCArray* arr = CCArray::create();
		for (auto& object : objects) {
			object->m_linkedGroup = id;
			arr->addObject(object);
		}
		LevelEditorLayer::get()->m_linkedGroupDict->setObject(arr, id);
    }

    inline void removeObjectsById(int id) {
        std::vector<GameObject*> toRemove;
        for (const auto& object : CCArrayExt<GameObject*>(LevelEditorLayer::get()->getAllObjects())) {
            if (object->belongsToGroup(id)) toRemove.push_back(object);
        }
        for (auto& object : toRemove) {
            LevelEditorLayer::get()->removeObject(object, true);
        }
    }

    inline vector<int> getObjectGroups(GameObject* object) {        
        if (!object) return {};        
        auto groups = object->m_groups;
        if (!groups) return {};        
        return vector<int>{groups->begin(), groups->end()};        
    }

    inline float inverseEditorScale() { return 1 / LevelEditorLayer::get()->m_objectLayer->getScale(); }

    inline vector<Ref<CreateMenuItem>>& tempCreateMenuItems() {
        static vector<Ref<CreateMenuItem>> v;
        return v;
    } 
  
    inline CCSprite* trimRenderTexture(CCRenderTexture* renderTexture) {
        CCImage* image = renderTexture->newCCImage(false);            
        auto width = image->getWidth();
        auto height = image->getHeight();
        auto data = image->getData();   
    
        int x0 = width, y0 = height, x1 = -1, y1 = -1;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (data[(y * width + x) * 4 + 3] > 8) {  
                    x0 = min(x0, x); x1 = max(x1, x);
                    y0 = min(y0, y); y1 = max(y1, y);
                }
            }
        }
        image->release();        
    
        float f = CC_CONTENT_SCALE_FACTOR();
        CCRect rect = { x0 / f,  y0 / f,  (x1 - x0 + 1) / f, (y1 - y0 + 1) / f };
        auto* sprite = CCSprite::createWithTexture(renderTexture->getSprite()->getTexture(), rect);
        sprite->setFlipY(true);                     
        return sprite;
    }

    inline bool isValidObjectId(int id) {
        static const vector<bool> table = [] {            
            vector<bool> t(4540, false);
            for (int v : validObjectIds) {
                t[v] = true;
            }
            return t;
        }();
        return id >= 0 && id < (int)table.size() && table[id];
    }
    

    //  

 

    class TouchBeganEvent : public Event<TouchBeganEvent, bool(CCTouch*)> {
    public:
        using Event::Event;
    };

    class TouchMovedEvent : public Event<TouchMovedEvent, bool(CCTouch*)> {
    public:
        using Event::Event;
    };

    class TouchEndedEvent : public Event<TouchEndedEvent, bool(CCTouch*)> {
    public:
        using Event::Event;
    };

    class CallbackLayer : public CCLayer {
    public:

        using touchCallback = std::function<void(CCTouch*, CCEvent*)>;

        static CallbackLayer* create(CCSize size = {0, 0}, int priority = kCCMenuHandlerPriority, bool checkBounds = true, bool swallowsTouches = true) {
            CallbackLayer* n = new CallbackLayer();
            if (n->init(size, priority, checkBounds, swallowsTouches)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }

        bool active = true;

        std::function<bool(CCTouch*, CCEvent*)> claimTouch = [](auto, auto){ return true; };

        std::vector<touchCallback> touchBeganListeners;
        std::vector<touchCallback> touchMovedListeners;
        std::vector<touchCallback> touchEndedListeners;

        std::vector<touchCallback> touchBeganOnceListeners;
        std::vector<touchCallback> touchEndedOnceListeners;

        std::vector<touchCallback> touchOutOfBoundsListeners;

    protected:

        bool init(CCSize size = {0, 0}, int priority = kCCMenuHandlerPriority, bool checkBounds = true, bool swallowsTouches = true) {
            if (!CCLayer::init()) return false;

            this->priority = priority;
            this->checkBounds = checkBounds;
            this->swallowsTouches = swallowsTouches;
            
            setTouchEnabled(true);
            setAnchorPoint({ 0.5, 0.5 });
            setContentSize(size);

            return true;
        }
        void registerWithTouchDispatcher(void) override {
            CCTouchDispatcher::get()->addTargetedDelegate(this, priority, swallowsTouches);
        }

        bool ccTouchBegan(CCTouch* touch, CCEvent* event) override {
            if (!active) return false;
            if (checkBounds) {
                CCPoint position = convertTouchToNodeSpace(touch);
                CCRect bounds = { 0, 0, getContentWidth(), getContentHeight() };
                if (!bounds.containsPoint(position)) {
                    for (auto& callback : touchOutOfBoundsListeners) {
                        callback(touch, event);
                    }
                    return false;
                }
            }
            if (claimTouch) {
                bool claimed = claimTouch(touch, event);
                if (claimed) {
                    for (auto& callback : touchBeganListeners) {
                        callback(touch, event);
                    }
                    auto callbacks = touchBeganOnceListeners;
                    for (auto& callback : callbacks) {
                        callback(touch, event);
                    }
                    touchBeganOnceListeners.clear();
                }
                return claimed;
            }
            return false;
        }
        void ccTouchMoved(CCTouch* touch, CCEvent* event) override {
            if (!active) return;
            for (auto& callback : touchMovedListeners) {
                callback(touch, event);
            }
        }
        void ccTouchEnded(CCTouch* touch, CCEvent* event) override {
            if (!active) return;
            for (auto& callback : touchEndedListeners) {
                callback(touch, event);
            }
            auto callbacks = touchEndedOnceListeners;
            for (auto& callback : callbacks) {
                callback(touch, event);
            }
            touchEndedOnceListeners.clear();
        }

        int priority;
        bool checkBounds;
        bool swallowsTouches;
        
    };

    class DragLayer : public CallbackLayer {
    public:

        static DragLayer* create(CCSize size = {0, 0}, int priority = kCCMenuHandlerPriority) {
            DragLayer* n = new DragLayer();
            if (n->init(size, priority)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }

        void cancelDrag() { drag = false; };

        std::function<CCPoint(CCPoint)> constrain = [](CCPoint position) { return position; };

    protected:

        bool init(CCSize size = {0, 0}, int priority = kCCMenuHandlerPriority) {
            if (!CallbackLayer::init(size, priority)) return false;           

            touchBeganListeners.push_back([&](CCTouch* touch, auto){
                drag = true;
                offset = getPosition() - getParent()->convertToNodeSpace(touch->getLocation());
            });
            touchMovedListeners.push_back([&](CCTouch* touch, auto) {
                if (!drag) return;
                CCPoint position = getParent()->convertToNodeSpace(touch->getLocation()) + offset;
                setPosition(constrain(position));
            });
            touchEndedListeners.push_back([&](CCTouch* touch, auto) {
                drag = false;
            });

            return true;
        }

        bool drag = false;
        CCPoint offset = {0, 0};

    };

}

template <>
struct matjson::Serialize<CCPoint> {
    static matjson::Value toJson(const CCPoint& point) {
        return matjson::makeObject({{"x", point.x}, {"y", point.y}});
    }
    static geode::Result<CCPoint> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(float x, value["x"].as<float>());
        GEODE_UNWRAP_INTO(float y, value["y"].as<float>());
        return Ok(CCPoint{x, y});
    }
};