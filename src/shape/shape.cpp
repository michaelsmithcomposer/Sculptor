#include "shape/shape.hpp"
#include "pathEditor/pathEditor.hpp"
#include "material/materialSelectPopup.hpp"
#include "manager.hpp"
#include "shapeUI.hpp"


namespace sculptor {

    Shape* Shape::createDefault(bool open) {
        auto editor = PathEditor::createDefault(open);        
        editor->setActive(false);
        return Shape::create(editor, {});
    }

    vector<Material*> Shape::getMaterials() {
        vector<Material*> result;
        for (const auto& instance : materialInstances) {
            result.push_back(instance->material);
        }
        return result;
    }
    void Shape::addMaterial(Material* material) {        
        materialInstances.push_back(MaterialInstance::create(material, this));
        if (ui) ui->updateMaterials();
    }   
    
    void Shape::onMaterialEdited(Material* material) {
        relink();
        if (ui) ui->updateMaterials();
    }

    PathData Shape::pathData(PathEffects effects) {
        return PathData::create(pathEditor, effects);
    }

    bool Shape::init(PathEditor* pathEditor, vector<Material*> materials) {
        if (!CCNode::init()) return false;
        scheduleUpdate();

        this->pathEditor = pathEditor;
        addChild(pathEditor);
        manager()->editorNode->addChild(this);

        anchorObject = ObjectState{ .id = 211, .position = {0, 0} }.create();

        pathEditedListener = PathEditedEvent(pathEditor).listen([this]() { onPathEdited(); });
        touchEndedListener = TouchEndedEvent().listen([this](CCTouch* touch) { onTouchEnded(); });

        return true;
    }    
    void Shape::update(float dt) {
		anchorObject->setOpacity(0);
		anchorObject->setVisible(false);		
		CCAffineTransform transform = anchorTransform();	

		if (!CCAffineTransformEqualToTransform(transform, lastAnchorTransform)) {			
			pathEditor->transformPath(CCAffineTransformConcat(CCAffineTransformInvert(lastAnchorTransform), transform));
			updateLastAnchorTransform();
		}
		selected = anchorObject->m_isSelected;
		if (lastSelected != selected) {
            if (selected) { onSelect(); }     
            else { onDeselect(); }
            lastSelected = selected;	
        }

        

    }

    void Shape::onSelect() {
		rebuild();
		anchorObject->updateCustomScaleX(bounds.size.width / gdUnit);
		anchorObject->updateCustomScaleY(bounds.size.height / gdUnit);
		updateLastAnchorTransform();
        ui = ShapeUI::create(this);
    }
    void Shape::onDeselect() {
		anchorObject->updateCustomScaleX(0.1);
		anchorObject->updateCustomScaleY(0.1);
		updateLastAnchorTransform();
        pathEditor->setActive(false);
        ui->destroy();
    }
    void Shape::onPathEdited() {
        bounds = pathEditor->bounds();
		updateAnchorPosition();
		rebuild();
    }
    void Shape::onTouchEnded() {
        if (anchorObject->m_isSelected) {
			updateAnchorWarp();
			if (Manager::get()->rotationControlActive) {
				EditorUI::get()->deactivateRotationControl();
				EditorUI::get()->activateRotationControl(nullptr);
			}
			else if (Manager::get()->scaleControlActive) {
				EditorUI::get()->deactivateScaleControl();
				EditorUI::get()->activateScaleControl(nullptr);
			}
			else if (Manager::get()->transformControlActive) {
				EditorUI::get()->deactivateTransformControl();
				EditorUI::get()->activateTransformControl(nullptr);
			}
		}
    }

    void Shape::updateAnchorPosition() {
        CCPoint mid = { bounds.getMidX(), bounds.getMidY() };
		anchorObject->setPosition(LevelEditorLayer::get()->m_objectLayer->convertToNodeSpace(manager()->editorNode->convertToWorldSpace(mid)));
		updateLastAnchorTransform();
    }
    void Shape::updateAnchorWarp() {
        anchorObject->updateCustomScaleX(bounds.size.width / gdUnit);
		anchorObject->updateCustomScaleY(bounds.size.height / gdUnit);
		anchorObject->setRotationX(0);
		anchorObject->setRotationY(0);
		updateLastAnchorTransform();
    }
    CCAffineTransform Shape::anchorTransform() {
        auto worldTransform = CCAffineTransformConcat(anchorObject->nodeToParentTransform(), LevelEditorLayer::get()->m_objectLayer->nodeToWorldTransform());
		return CCAffineTransformConcat(worldTransform, manager()->editorNode->worldToNodeTransform());
    }

    void Shape::rebuild() {
		for (auto& instance : materialInstances) {
			instance->rebuild();
		}	
		relink();
    }
    void Shape::relink() {
        std::vector<Ref<GameObject>> objects;		
		for (const auto& instance : materialInstances) {
			objects.append_range(instance->objects);
		}
        objects.push_back(anchorObject);
		linkObjects(objects);
    }

}