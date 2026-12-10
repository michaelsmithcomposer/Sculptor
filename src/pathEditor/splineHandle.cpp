#include "splineHandle.hpp"
#include "pathNode.hpp"
#include "pathEditor.hpp"

namespace sculptor {  

    bool SplineHandle::init(PathNode* node) {
        if (!DragLayer::init(size)) return false;

        this->node = node;
        
        auto sprite = CCSprite::createWithSpriteFrameName("warpBtn_01_001.png");
        sprite->setScale(size.height / sprite->getContentHeight());
        addChildAtPosition(sprite, Anchor::Center);

        constrain = [this](CCPoint position) {            
            if (position.getLength() < minDistance) return position.normalize() * minDistance;
            return position;
        };
        
        touchMovedListeners.push_back([this](CCTouch* touch, auto) {              
            if (!opposite) return;            
            opposite->setPosition(-getPosition());  
            this->node->editor->onEdit();       
        });

        return true;
    }

}