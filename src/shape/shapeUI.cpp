#include "shapeUI.hpp"
#include "shape.hpp"
#include "pathEditor/pathEditor.hpp"
#include "material/materialScroll.hpp"
#include "material/materialSelectPopup.hpp"
#include <alphalaneous.alphas-ui-pack/API.hpp>

namespace sculptor {

    void ShapeUI::destroy() {
        this->shape->ui = nullptr;
        base->removeFromParent();
        removeFromParent();
    }

    bool ShapeUI::init(Shape* shape) {
        if (!CCDrawNode::init()) return false;
        scheduleUpdate();

        this->shape = shape;
        shape->addChild(this);        

        base = BlurBase::create(size);     
        base->setZOrder(50);
        base->setAnchorPoint({0, 1});   
        EditorUI::get()->addChild(base);                   
        
        CCNode* column = CCNode::create();
        column->setContentSize(size);       
        column->setLayout(SimpleColumnLayout::create()->setMainAxisAlignment(MainAxisAlignment::Between)); 
        base->addChild(column);   
        
        auto pathLabel = roundedRect({size.width, labelHeight});
        pathLabel->setLayout(SimpleColumnLayout::create()->setCrossAxisScaling(AxisScaling::Scale)->setMinRelativeScale(nullopt)->setPadding(Padding::vertical(2)));
        pathLabel->addChild(Label::create("Path", "chatFont.fnt"));
        pathLabel->updateLayout();
        
        auto pathRow = CCMenu::create();
        pathRow->setContentSize({size.width, rowHeight});
        pathRow->setLayout(SimpleRowLayout::create()->setMainAxisAlignment(MainAxisAlignment::End)->setCrossAxisScaling(AxisScaling::ScaleDown)->setMinRelativeScale(nullopt)); 
        pathRow->addChild(CCMenuItemExt::createToggler(
            Base::create({rowHeight, rowHeight}, Colors::dark)->with(CCSprite::create("eye_open.png"_spr)), 
            Base::create({rowHeight, rowHeight}, Colors::dark)->with(CCSprite::create("eye_closed.png"_spr)), 
            [&](auto) { this->shape->pathEditor->swapActive(); }
        ));
        pathRow->updateLayout();

        auto materialLabel = roundedRect({size.width, labelHeight});
        materialLabel->setLayout(SimpleColumnLayout::create()->setCrossAxisScaling(AxisScaling::Scale)->setMinRelativeScale(nullopt)->setPadding(Padding::vertical(2)));
        materialLabel->addChild(Label::create("Materials", "chatFont.fnt"));
        materialLabel->updateLayout();

        materialScroll = MaterialScroll::create({size.width, rowHeight * 3}, rowHeight);            

        editButton = CCMenuItemExt::createSpriteExtra(Base::create({size.width / 3, labelHeight})->with(CCSprite::create("edit.png"_spr)), [](auto) {});
        copyButton = CCMenuItemExt::createSpriteExtra(Base::create({size.width / 3, labelHeight})->with(CCSprite::create("copy.png"_spr)), [](auto) {});
        deleteButton = CCMenuItemExt::createSpriteExtra(Base::create({size.width / 3, labelHeight})->with(CCSprite::create("trash.png"_spr)), [](auto) {});
        auto optionRow = CCMenu::create();        
        optionRow->setContentSize({size.width, labelHeight});
        optionRow->setLayout(SimpleRowLayout::create());        
        optionRow->addChild(editButton);
        optionRow->addChild(copyButton);
        optionRow->addChild(deleteButton);
        optionRow->updateLayout();

        column->addChild(pathLabel);
        column->addChild(pathRow);
        column->addChild(materialLabel);
        column->addChild(materialScroll);
        column->addChild(optionRow);
        column->updateLayout();      
        
        updateMaterials();        

        return true;
    }   

    void ShapeUI::update(float dt) {    
        clear(); 
        CCPoint position = shape->bounds.origin + CCPoint{ shape->bounds.size.width + 30, shape->bounds.size.height };
        base->setPosition(EditorUI::get()->convertToNodeSpace(shape->convertToWorldSpace(position)));
        if (shape->selected && !shape->pathEditor->active) {                              
            drawDashedPath(this, ClosedPath::fromCCRect(shape->bounds), 4 * inverseEditorScale(), 0.35, 0.25 * inverseEditorScale(), { 0.2, 1, 0.2, 1 });
        }  
    }
    void ShapeUI::updateMaterials() {
        materialScroll->setContent(
            shape->getMaterials(),
            [&](Material* material) { onSelectMaterialButton(material); },
            [&]() { onAddMaterialButton(); },
            selectedMaterial
        );
        bool enabled = selectedMaterial != nullptr;
        int opacity = enabled ? 255 : 50;                    
        editButton->setEnabled(enabled);
        copyButton->setEnabled(enabled);
        deleteButton->setEnabled(enabled);
        editButton->setOpacity(opacity);
        copyButton->setOpacity(opacity);
        deleteButton->setOpacity(opacity);           
    }

    void ShapeUI::onSelectMaterialButton(Material* material) {
        this->selectedMaterial = material;
        this->updateMaterials();
    }
    void ShapeUI::onAddMaterialButton() {       
        materialSelectPopup = MaterialSelectPopup::create([&](Material* material) {
            shape->addMaterial(material);
        });
        materialSelectPopup->show();
    }

}