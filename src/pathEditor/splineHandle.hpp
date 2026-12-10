#pragma once
#include "lib/utilities.hpp"

namespace sculptor {   

    class PathNode;

    class SplineHandle : public DragLayer {
    public:

        static SplineHandle* create(PathNode* node) {
            SplineHandle* n = new SplineHandle();
            if (n->init(node)) {
                n->autorelease();
                return n;
            }
            delete n;
            return nullptr;
        }      

        SplineHandle* opposite = nullptr;

    protected:
    
        bool init(PathNode* node);     

        PathNode* node;

        static constexpr float minDistance = 15;
        static constexpr CCSize size = { 11, 11 };

    };

}