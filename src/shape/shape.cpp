#include "shape/shape.hpp"
#include "pathEditor/pathEditor.hpp"
#include "material/materialSelectPopup.hpp"
#include "manager.hpp"
#include "shapeUI.hpp"


namespace sculptor {

    Shape* Shape::createDefault(bool open, CCPoint position) {
        auto editor = PathEditor::createDefault(open, position);        
        editor->setActive(false);        
        auto m = manager();
        auto materials = m->getMaterials();        
        return Shape::create(editor, {materials.empty() ? m->copyMaterial(m->getMaterialTemplates().front()) : materials.front()});
    }

    vector<MaterialInstance*> Shape::getMaterials() {
        vector<MaterialInstance*> result;
        for (const auto& instance : materialInstances) {
            result.push_back(instance.get());
        }
        return result;
    }
    void Shape::addMaterial(Material* material) {        
        materialInstances.push_back(MaterialInstance::create(material, this));
        if (ui) ui->updateMaterials();
    }   
    void Shape::removeMaterial(MaterialInstance* material) {
        material->removeObjects();
        std::erase_if(materialInstances, [material](const unique_ptr<MaterialInstance>& m) { return m.get() == material; });
        if (ui) ui->updateMaterials();
    }    
    void Shape::onMaterialEdited(Material* material) {
        relink();        
        if (ui) ui->updateMaterials();
    }

    PathData Shape::pathData() {
        return PathData::create(pathEditor);
    }

    bool Shape::init(PathEditor* pathEditor, vector<Material*> materials) {
        if (!CCNode::init()) return false;
        scheduleUpdate();

        this->pathEditor = pathEditor;
        addChild(pathEditor);
        for (const auto& material : materials) {
            addMaterial(material);
        }        

        anchorObject = ObjectState{ .id = 211, .position = {15, 15} }.create();              

        pathEditedListener = PathEditedEvent(pathEditor).listen([this]() { onPathEdited(); });
        touchEndedListener = TouchEndedEvent().listen([this](CCTouch* touch) { onTouchEnded(); });
       
        
        relink();

        return true;
    }    
    void Shape::update(float dt) {             
        if (!LevelEditorLayer::get()->findGameObject(anchorObject->m_uniqueID)) {            
            onAnchorRemoved();
            return;
        }   
        anchorObject->setOpacity(0);
        anchorObject->setVisible(false);		
        CCAffineTransform transform = anchorTransform();	
        if (!isClose(transform, lastAnchorTransform)) {			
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
        if (ui) ui->destroy();
    }
    void Shape::onAnchorRemoved() {  
        log::info("removed");      
        for (const auto& instance : materialInstances) {
            instance->removeObjects();
        }
        if (ui) ui->destroy();
        manager()->removeShape(this);
    }
    void Shape::onPathEdited() {        
        bounds = pathEditor->bounds();
		updateAnchorPosition();
		rebuild();
        for (const auto& instance : materialInstances) {
            if (instance->scriptResult.isErr()) {
                instance->removeObjects();
            }
        }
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

    GameObject* Shape::getAnchorObject() {
        return anchorObject;
    }
    void Shape::addObjectsToGroup(int id) {
        for (const auto& materialInstance : materialInstances) {
            for (const auto& object : materialInstance->objects) {
                object->addToGroup(id);
            }
        }
        anchorObject->addToGroup(id);
    }

    matjson::Value Shape::toJson() {
        vector<int> materialValues;
        for (const auto& materialInstance : materialInstances) {
            materialValues.push_back(manager()->materialId(materialInstance->material));
        }
        return matjson::makeObject({{"pathEditor", pathEditor->toJson()}, {"materials", materialValues}});
    }
    Result<Shape*> Shape::fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(PathEditor* pathEditor, PathEditor::fromJson(value["pathEditor"]));
        GEODE_UNWRAP_INTO(vector<int> materialValues, value["materials"].as<vector<int>>());
        vector<Material*> materials;
        auto m = manager()->getMaterials();
        for (const auto& id : materialValues) {
            if (id >= 0 && id < m.size()) {
                materials.push_back(m[id]);
            }
        }
        return Ok(Shape::create(pathEditor, materials));
    }

}