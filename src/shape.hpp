#pragma once
#include "lib/utilities.hpp"
#include "lib/ui/ui.hpp"

namespace sculptor {

    class PathEditor;

    class Shape : public CCDrawNode {
    public:

        static Shape* create(PathEditor* pathEditor) {
            Shape* n = new Shape();
			if (n->init(pathEditor)) {
				n->autorelease();
				return n;
			}
			delete n;
			return nullptr;
        }
        static Shape* createDefault(bool open);      

    private:

        bool init(PathEditor* pathEditor);
        void update(float dt) override;

        void onSelect();
        void onDeselect();
        void onPathEdited();
        void onTouchEnded();

        void updateAnchorPosition();
		void updateAnchorWarp();
		CCAffineTransform anchorTransform();
		void updateLastAnchorTransform() { lastAnchorTransform = anchorTransform(); }
		
		Ref<GameObject> anchorObject;
		CCAffineTransform lastAnchorTransform = CCAffineTransformMakeIdentity();		

        void createUI();
        void destroyUI();
        void updateUI();

        void rebuild();
        void relink();

        PathEditor* pathEditor;

        CCNode* ui = nullptr;
        CCNode* uiColumn = nullptr;
        CCMenu* uiMenu = nullptr;
        static constexpr float uiWidth = 100;
        static constexpr float uiRowHeight = 30;

        bool selected = false;
        bool lastSelected = false;	
        CCRect bounds;

        ListenerHandle pathEditedListener;
        ListenerHandle touchEndedListener;

    };

}