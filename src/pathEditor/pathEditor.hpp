#pragma once
#include "lib/utilities.hpp"
#include "lib/geometry.hpp"
#include "pathNode.hpp"

namespace sculptor {    

    

    class PathEditor : public CallbackLayer {
    public:
    
        friend class PathNode;  
        using Type = PathNode::Type;

        static PathEditor* create(bool open) {
            PathEditor* n = new PathEditor();
            if (n->init(open)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }
        static PathEditor* createDefault(bool open, CCPoint position);       

        void onEdit();

        void setActive(bool active);
        void swapActive();
        void transformPath(CCAffineTransform transform);     
        void setQuality(float quality);   

        CCRect bounds();

        matjson::Value toJson();
        static Result<PathEditor*> fromJson(const matjson::Value& value);

        bool active = false;
        float quality = 1;

        friend class PathData;

    protected:

        bool init(bool open);
       
        bool onTouch(CCTouch* touch);
        void onTouchedPath(PathNode* nearestNode, CCPoint position, CCPoint projection);
		void onTouchedControlPath(PathNode* nearestNode, CCPoint position);		
        
        PathNode* addNode(PathNode::Type type, CCPoint position, bool doCallback = true, bool drag = false);
        PathNode* addBranch(PathNode* parent);
        void removeNode(PathNode* node, bool doCallback = true);   
        void convertNode(PathNode* node);
        int nodeId(PathNode* node);
        
        vector<vector<PathNode*>> segments();        
        
        Path approximateSegment(vector<PathNode*> segment);  
        void approximateSpanningPath(Path& result, PathNode* origin = nullptr);     

        vector<PathNode*> nodes;        
        PathNode* root = nullptr;
        CCDrawNode* drawNode = nullptr;
        ListenerHandle dragListener;   
        
        Paths paths;
        ClosedPath spanningPath;

        bool open;
        
        

       

    };

    class PathEditedEvent : public Event<PathEditedEvent, bool(), PathEditor*> {
    public:
        using Event::Event;
    };

}

