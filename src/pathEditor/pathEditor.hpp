#pragma once
#include "lib/utilities.hpp"
#include "lib/geometry.hpp"
#include "pathNode.hpp"
#include "pathData.hpp"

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
        static PathEditor* createDefault(bool open);

        void onEdit();

        void setActive(bool active);
        void swapActive();
        void transformPath(CCAffineTransform transform);
        PathData toPathData(float inflate);

        CCRect bounds();

        bool active = false;

            

    protected:

        bool init(bool open);
       
        bool onTouch(CCTouch* touch);
        void onTouchedPath(PathNode* nearestNode, CCPoint position, CCPoint projection);
		void onTouchedControlPath(PathNode* nearestNode, CCPoint position);		
        
        PathNode* addNode(PathNode::Type type, CCPoint position, bool doCallback = true, bool drag = false);
        PathNode* addBranch(PathNode* parent);
        void removeNode(PathNode* node, bool doCallback = true);   
        void convertNode(PathNode* node);
        
        vector<vector<PathNode*>> segments();
        vector<vector<PathNode*>> spanningSegments(PathNode* origin = nullptr);     
        
        Path approximateSegment(vector<PathNode*> segment);        

        vector<PathNode*> nodes;        
        PathNode* root = nullptr;
        CCDrawNode* drawNode = nullptr;
        ListenerHandle dragListener;   
        
        Paths paths;
        ClosedPath spanningPath;

        bool open;
        
        float quality = 1;

       

    };

    class PathEditedEvent : public Event<PathEditedEvent, bool(), PathEditor*> {
    public:
        using Event::Event;
    };

}

