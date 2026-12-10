#include "shape.hpp"
#include "pathEditor/pathEditor.hpp"
#include "manager.hpp"


namespace sculptor {

    Shape* Shape::createDefault(bool open) {
        auto editor = PathEditor::createDefault(open);
        editor->setActive(false);
        return Shape::create(editor);
    }
    bool Shape::init(PathEditor* pathEditor) {
        if (!CCDrawNode::init()) return false;
        scheduleUpdate();

        this->pathEditor = pathEditor;
        addChild(pathEditor);
        manager()->editorNode->addChild(this);

        anchorObject = ObjectState{ .ID = 211, .position = {0, 0} }.create();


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

        updateUI();

    }

    void Shape::onSelect() {
		rebuild();
		anchorObject->updateCustomScaleX(bounds.size.width / gdUnit);
		anchorObject->updateCustomScaleY(bounds.size.height / gdUnit);
		updateLastAnchorTransform();
        createUI();
    }
    void Shape::onDeselect() {
		anchorObject->updateCustomScaleX(0.1);
		anchorObject->updateCustomScaleY(0.1);
		updateLastAnchorTransform();
        pathEditor->setActive(false);
        destroyUI();
    }
    void Shape::onPathEdited() {
        bounds = pathEditor->bounds();
		updateAnchorPosition();
		
        

		// rebuild();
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

    void Shape::createUI() {
        if (ui) return;
        ui = CCNode::create();          
        ui->setAnchorPoint({0, 0});   
        addChild(ui);                    
        
        uiColumn = CCNode::create();
        ui->addChild(uiColumn);
        uiColumn->setLayout(SimpleColumnLayout::create()->setMainAxisAlignment(MainAxisAlignment::Start)); 

        auto b = Base::create({uiWidth, uiRowHeight});        
        b->setLayout(SimpleRowLayout::create()->setCrossAxisScaling(AxisScaling::ScaleDown)->setMinRelativeScale(nullopt));
        b->addChild(Label::create("Path Editor", "chatFont.fnt"));   
        auto on = BasedButtonSprite::create(CCSprite::create("eye_open.png"_spr), BaseType::Editor, (int)EditorBaseSize::Normal, (int)EditorBaseColor::Gray);
        auto off = BasedButtonSprite::create(CCSprite::create("eye_closed.png"_spr), BaseType::Editor, (int)EditorBaseSize::Normal, (int)EditorBaseColor::Gray);
        b->addChild(createMenuWithToggler({uiRowHeight, uiRowHeight}, on, off, [this](auto) { this->pathEditor->swapActive(); }));
        b->updateLayout();

        uiColumn->addChild(b);
        uiColumn->updateLayout(); 

    }
    void Shape::destroyUI() {
        if (!ui) return;
        ui->removeFromParent();
        ui = nullptr;
        clear();
    }
    void Shape::updateUI() {
        clear();   
        if (!ui) return;
        ui->setPosition(bounds.origin + CCPoint{ bounds.size.width + 10, 0 });
        ui->setContentSize({uiWidth, bounds.size.height});  
        ui->updateLayout();
        uiColumn->setScaledContentSize({uiWidth, bounds.size.height});         
        uiColumn->updateLayout();        
        

        if (selected && !pathEditor->active) {                              
            drawDashedPath(this, ClosedPath::fromCCRect(bounds), 4 * inverseEditorScale(), 0.35, 0.25 * inverseEditorScale(), { 1, 1, 1, 1 });
        }
        
    }

    void Shape::rebuild() {

    }
    void Shape::relink() {

    }

}