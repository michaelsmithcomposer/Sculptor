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
        static Shape* createDefault(bool open, CCPoint position);    
        
        vector<MaterialInstance*> getMaterials();
        void addMaterial(Material* material);     
        void removeMaterial(MaterialInstance* material);  
        void onMaterialEdited(Material* material);

        PathData pathData();

        GameObject* getAnchorObject();        
        void addObjectsToGroup(int id);
        

        void rebuild();
        void relink();

        matjson::Value toJson();
        static Result<Shape*> fromJson(const matjson::Value& value);        

        friend class ShapeUI;

    private:

        bool init(PathEditor* pathEditor, vector<Material*> materials);
        void update(float dt) override;

        void onSelect();
        void onDeselect();     
        void onAnchorRemoved();   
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