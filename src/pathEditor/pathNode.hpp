#pragma once
#include "lib/utilities.hpp"
#include "lib/geometry.hpp"

namespace sculptor {

    class PathEditor;
    class SplineHandle;  

    class PathNode : public DragLayer {
    public:       

        enum class Type {
            Vertex,
            Control
        };

        static PathNode* create(PathEditor* editor, Type type, CCPoint position) {
            PathNode* n = new PathNode();
            if (n->init(editor, type, position)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }

        void setType(Type type);
        void swapType();
        void setSpline(bool spline);

        void connectChild(PathNode* child);
		void disconnectFromParent();

        PathNode* nextVertex();
        vector<PathNode*> parentSegment();
        vector<PathNode*> descendants();            

        Type type;
        bool spline = false;

        PathNode* parent = nullptr;
        vector<PathNode*> children;
        PathEditor* editor = nullptr; 
        CCNode* splineNode = nullptr;
        SplineHandle* inSplineHandle = nullptr;
        SplineHandle* outSplineHandle = nullptr;

    private:

        bool init(PathEditor* editor, Type type, CCPoint position);
        void update(float dt);

        void onTouchBegan(CCTouch* touch);
        void onTouchEnded(CCTouch* touch);
        void onTap();

        void createSplineHandles();
        void destroySplineHandles();

        

              

        CCSprite* sprite = nullptr;
        

        CCPoint touchBeganPosition;
        std::chrono::steady_clock::time_point touchBeganTime;        

        static constexpr float tapRadius = 8;
        static constexpr int tapDuration = 500;
        static constexpr CCSize size = { 11, 11 };

        inline static std::unordered_map<Type, string> textures = {
			{Type::Vertex, "warpBtn_02_001.png"},
			{Type::Control, "warpBtn_01_001.png"}
		};		

    };
   

}