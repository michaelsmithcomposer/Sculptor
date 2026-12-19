#pragma once
#include "lib/utilities.hpp"
#include "lib/ui.hpp"
#include "material/materialInstance.hpp"
#include "pathEditor/pathData.hpp"

namespace sculptor {

    class PathEditor;   
    

    class Shape : public CCNode {
    public:

        static Shape* create(PathEditor* pathEditor, vector<Material*> materials) {
            Shape* n = new Shape();
			if (n->init(pathEditor, materials)) {
				n->autorelease();
				return n;
			}
			delete n;
			return nullptr;
        }
        static Shape* createDefault(bool open);    
        
        vector<Material*> getMaterials();
        void addMaterial(Material* material);       
        void onMaterialEdited(Material* material);

        PathData pathData(PathEffects effects);

        void rebuild();
        void relink();

        
        

        friend class ShapeUI;

    private:

        bool init(PathEditor* pathEditor, vector<Material*> materials);
        void update(float dt) override;

        void onSelect();
        void onDeselect();
        void onPathEdited();
        
        void onTouchEnded();

        void updateAnchorPosition();
		void updateAnchorWarp();
		CCAffineTransform anchorTransform();
		void updateLastAnchorTransform() { lastAnchorTransform = anchorTransform(); }

        ShapeUI* ui = nullptr;
        PathEditor* pathEditor;     
        vector<unique_ptr<MaterialInstance>> materialInstances;
		
		Ref<GameObject> anchorObject;
		CCAffineTransform lastAnchorTransform = CCAffineTransformMakeIdentity();	         

        bool selected = false;
        bool lastSelected = false;	
        CCRect bounds;

        ListenerHandle pathEditedListener;
        ListenerHandle touchEndedListener;

    };

}