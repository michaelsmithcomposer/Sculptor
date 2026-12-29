#include "pathNode.hpp"
#include "pathEditor.hpp"
#include "splineHandle.hpp"

namespace sculptor {

    bool PathNode::init(PathEditor* editor, Type type, CCPoint position) {
        if (!DragLayer::init(size)) { return false; }
        scheduleUpdate();   
         
        this->editor = editor;               
        setType(type);
        setPosition(position);      
        
        splineNode = CCNode::create();                
        addChildAtPosition(splineNode, Anchor::Center);                    

        touchBeganListeners.push_back([this](CCTouch* touch, auto) { onTouchBegan(touch); });
        touchMovedListeners.push_back([this](auto, auto) { this->editor->onEdit(); });
        touchEndedListeners.push_back([this](CCTouch* touch, auto) { onTouchEnded(touch); });        

        return true;        
    }    
    void PathNode::update(float dt) {
        setScale(inverseEditorScale());
        splineNode->setScale(1.f / getScale());     
        if (inSplineHandle) inSplineHandle->setScale(getScale());   
        if (outSplineHandle) outSplineHandle->setScale(getScale());
    }

    void PathNode::onTouchBegan(CCTouch *touch) {
        touchBeganPosition = touch->getLocation();
        touchBeganTime = std::chrono::steady_clock::now();

        if (altPressed()) {
            if (!editor->open || this->type == Type::Control) {
                editor->convertNode(this);
            } else {
                editor->addBranch(this);
            }
            editor->onEdit();
        } else if (ctrlPressed()) { 
            if (type == Type::Vertex) {
                setSpline(!spline);
                editor->onEdit();
            }               
        } else if (shiftPressed()) {
            editor->removeNode(this);
        }
    }
    void PathNode::onTouchEnded(CCTouch *touch) {
        auto radius = (touch->getLocation() - touchBeganPosition).getLength();	
        auto time = std::chrono::steady_clock::now();
        int duration = duration_cast<std::chrono::milliseconds>(time - touchBeganTime).count();
        if (radius < tapRadius && duration < tapDuration) onTap();
    }
    void PathNode::onTap() {

    }
    
    void PathNode::setType(Type type) {
        this->type = type;

        if (sprite) { sprite->removeFromParent(); };
        sprite = CCSprite::createWithSpriteFrameName(textures.at(type).c_str());
        sprite->setScale(size.height / sprite->getContentHeight());
        sprite->setAnchorPoint({0.5, 0.5});
        sprite->setColor(type == Type::Vertex ? ccc3(255, 255, 255) : ccc3(195, 195, 195));
        addChildAtPosition(sprite, Anchor::Center);    
        
        
    }
    void PathNode::swapType() {

        setType(type == Type::Vertex ? Type::Control : Type::Vertex);
    }
    void PathNode::setSpline(bool spline) {
        this->spline = spline;
        if (spline) {
            createSplineHandles();
        } else {
            destroySplineHandles();
        }
    }

    void PathNode::connectChild(PathNode* child) {
		child->disconnectFromParent();
		child->parent = this;
		children.push_back(child);
	}
	void PathNode::disconnectFromParent() {
		if (parent) {
			std::erase(parent->children, this);
			parent = nullptr;
		}
	}

    PathNode* PathNode::nextVertex() {
        PathNode* node = this;
        while (node->type == Type::Control) {
            node = node->children.front();
        }
        return node;
    }
    vector<PathNode*> PathNode::parentSegment() {        
        if (type == Type::Control || !parent) return {};        
        vector<PathNode*> result;
        PathNode* node = this;
        result.push_back(node);
        do {            
            node = node->parent;
            result.push_back(node);
        } while (node->type == Type::Control);
        return result;        
    }
    vector<PathNode*> PathNode::descendants() {
        if (editor->open) {
            auto c = children;
            for (const auto& child : children) {
                c.append_range(child->descendants());
            }
            return c;
        } 
        return editor->nodes;
    }

  
   

    void PathNode::createSplineHandles() {
        CCPoint parentPosition = (parent) ? parent->getPosition() : CCPoint{ 0, 0 };
        CCPoint childPosition = (!children.empty()) ? children.front()->getPosition() : CCPoint{ 0, 0 };
        CCPoint difference = parentPosition - childPosition;
        CCPoint offset = fromPolar(20, atan2(difference.y, difference.x));

        if (!inSplineHandle) {
            inSplineHandle = SplineHandle::create(this);
            splineNode->addChild(inSplineHandle);
            inSplineHandle->setPosition(-offset);
        }     
        if (!outSplineHandle) {
            outSplineHandle = SplineHandle::create(this);        
            splineNode->addChild(outSplineHandle);        
            outSplineHandle->setPosition(offset);
        }   
        inSplineHandle->opposite = outSplineHandle;
        outSplineHandle->opposite = inSplineHandle;
    }
    void PathNode::destroySplineHandles() {
        if (inSplineHandle) {
            inSplineHandle->removeFromParent();
            inSplineHandle = nullptr;
        }
        if (outSplineHandle) {
            outSplineHandle->removeFromParent();
            outSplineHandle = nullptr;
        }
    }


}