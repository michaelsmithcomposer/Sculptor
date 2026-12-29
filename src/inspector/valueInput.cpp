#include "valueInput.hpp"
#include "numberInput.hpp"
#include "listInput.hpp"
#include "objectSelectPopup.hpp"

namespace sculptor {

    ValueInput* ValueInput::fromInput(Input input) {        
        return std::visit(
            overloaded{
                [&](float v) -> ValueInput*         { return FloatInput::create(input); },
                [&](bool v) -> ValueInput*          { return BoolInput::create(input); },
                [&](Point v) -> ValueInput*         { return PointInput::create(input); },
                [&](Line v) -> ValueInput*          { return LineInput::create(input); },
                [&](Triangle v) -> ValueInput*      { return TriangleInput::create(input); },                
                [&](Box v) -> ValueInput*           { return BoxInput::create(input); },
                [&](Transform v) -> ValueInput*     { return TransformInput::create(input); },
                [&](ObjectId v) -> ValueInput*      { return ObjectIdInput::create(input); },
                [&](ColorChannel v) -> ValueInput*  { return ColorChannelInput::create(input); },
                [&](Color v) -> ValueInput*         { return ColorInput::create(input); },
                [&](Hsv v) -> ValueInput*           { return HsvInput::create(input); },
                [&](List v) -> ValueInput*          { return ListInput::create(input); },
                [&](auto) -> ValueInput*            { return nullptr; },
            }, 
            input.value
        );        
    }
    vector<NineSlice*> ValueInput::getBases(float width) {
        return { roundedRect({width, getContentHeight()}) };
    } 


    //

    bool FloatInput::init(Input input) {        
        if (!ValueInput::init(unitSize, input)) return false;        

        numberInput = NumberInput::create(unitSize, lang::as<float>(input.value).unwrap(), input.leadingDigits, input.trailingDigits);
        numberInput->setEditCallback([&](auto) { this->onEdit(); });
        contentNode->addChildAtPosition(numberInput, Anchor::Center);

        return true;
    }
    void FloatInput::setValue(Value value) {
        numberInput->setValue(lang::as<float>(value).unwrap());
    }
    Value FloatInput::getValue() {
        return numberInput->getValue();
    }

    //

    bool BoolInput::init(Input input) {
        if (!ValueInput::init(unitSize, input)) return false;

        auto menu = CCMenu::create();
        menu->setContentSize(unitSize);    
        menu->setLayout(SimpleRowLayout::create()->setMainAxisScaling(AxisScaling::ScaleDown)->setCrossAxisScaling(AxisScaling::ScaleDown)->setMinRelativeScale(nullopt));           
        contentNode->addChildAtPosition(menu, Anchor::Center);
        toggler = CCMenuItemExt::createTogglerWithStandardSprites(1, [&](auto) { this->onEdit(); });           
        menu->addChild(toggler);
        menu->updateLayout();
        setValue(input.value);

        return true;
    }
    void BoolInput::setValue(Value value) {
        toggler->toggle(lang::as<bool>(value).unwrap());                
    }
    Value BoolInput::getValue() {
        return toggler->m_toggled;
    }

    //

    bool PointInput::init(Input input) {
        if (!ValueInput::init({unitSize.width * 2, unitSize.height}, input)) return false;

        Point point = lang::as<Point>(input.value).unwrap();
        xInput = NumberInput::create(unitSize, point.x, input.leadingDigits, input.trailingDigits);        
        yInput = NumberInput::create(unitSize, point.y, input.leadingDigits, input.trailingDigits);
        xInput->setEditCallback([&](auto) { this->onEdit(); });
        yInput->setEditCallback([&](auto) { this->onEdit(); });
        contentNode->setLayout(SimpleRowLayout::create());
        contentNode->addChild(xInput);
        contentNode->addChild(yInput);
        contentNode->updateLayout();

        return true;
    }
    void PointInput::setValue(Value value) {
        Point point = lang::as<Point>(value).unwrap();
        xInput->setValue(point.x);
        yInput->setValue(point.y);        
    }
    Value PointInput::getValue() {   
        return Point{xInput->getValue(), yInput->getValue()};       
    }

    //

    bool LineInput::init(Input input) {
        CCSize size = {unitSize.width * 2 + sideLabelSize.width, unitSize.height * 2};
        CCSize rowSize = {unitSize.width * 2 + sideLabelSize.width, unitSize.height};
        if (!ValueInput::init(size, input)) return false;

        Line line = lang::as<Line>(input.value).unwrap();
        axInput = NumberInput::create(unitSize, line.a.x, input.leadingDigits, input.trailingDigits);
        ayInput = NumberInput::create(unitSize, line.b.y, input.leadingDigits, input.trailingDigits);
        bxInput = NumberInput::create(unitSize, line.a.x, input.leadingDigits, input.trailingDigits);
        byInput = NumberInput::create(unitSize, line.b.y, input.leadingDigits, input.trailingDigits);
        axInput->setEditCallback([&](auto) { this->onEdit(); });
        ayInput->setEditCallback([&](auto) { this->onEdit(); });
        bxInput->setEditCallback([&](auto) { this->onEdit(); });
        byInput->setEditCallback([&](auto) { this->onEdit(); });
       
        contentNode->setLayout(SimpleColumnLayout::create());
        contentNode->addChild(createRow(rowSize, "a", {axInput, ayInput}));  
        contentNode->addChild(createRow(rowSize, "b", {bxInput, byInput}));
        contentNode->updateLayout();

        return true;
    }
    void LineInput::setValue(Value value) {
        Line line = lang::as<Line>(value).unwrap();
        axInput->setValue(line.a.x);
        ayInput->setValue(line.a.y);
        bxInput->setValue(line.b.x);
        byInput->setValue(line.b.y);        
    }
    Value LineInput::getValue() {        
        return Line{{axInput->getValue(), ayInput->getValue()}, {bxInput->getValue(), byInput->getValue()}};       
    }
    
    //

    bool TriangleInput::init(Input input) {
        CCSize size = {unitSize.width * 2 + sideLabelSize.width, unitSize.height * 3};
        CCSize rowSize = {unitSize.width * 2 + sideLabelSize.width, unitSize.height};
        if (!ValueInput::init(size, input)) return false;

        Triangle triangle = lang::as<Triangle>(input.value).unwrap();
        axInput = NumberInput::create(unitSize, triangle.a.x, input.leadingDigits, input.trailingDigits);
        ayInput = NumberInput::create(unitSize, triangle.b.y, input.leadingDigits, input.trailingDigits);
        bxInput = NumberInput::create(unitSize, triangle.a.x, input.leadingDigits, input.trailingDigits);
        byInput = NumberInput::create(unitSize, triangle.b.y, input.leadingDigits, input.trailingDigits);
        cxInput = NumberInput::create(unitSize, triangle.c.x, input.leadingDigits, input.trailingDigits);
        cyInput = NumberInput::create(unitSize, triangle.c.y, input.leadingDigits, input.trailingDigits);
        axInput->setEditCallback([&](auto) { this->onEdit(); });
        ayInput->setEditCallback([&](auto) { this->onEdit(); });
        bxInput->setEditCallback([&](auto) { this->onEdit(); });
        byInput->setEditCallback([&](auto) { this->onEdit(); });
        cxInput->setEditCallback([&](auto) { this->onEdit(); });
        cyInput->setEditCallback([&](auto) { this->onEdit(); });
       
        contentNode->setLayout(SimpleColumnLayout::create());               
        contentNode->addChild(createRow(rowSize, "a", {axInput, ayInput}));  
        contentNode->addChild(createRow(rowSize, "b", {bxInput, byInput}));
        contentNode->addChild(createRow(rowSize, "c", {cxInput, cyInput}));
        contentNode->updateLayout();

        return true;
    }
    void TriangleInput::setValue(Value value) {
        Triangle triangle = lang::as<Triangle>(value).unwrap();
        axInput->setValue(triangle.a.x);
        ayInput->setValue(triangle.a.y);
        bxInput->setValue(triangle.b.x);
        byInput->setValue(triangle.b.y);
        cxInput->setValue(triangle.c.x);
        cyInput->setValue(triangle.c.y);        
    }
    Value TriangleInput::getValue() {        
        return Triangle{{axInput->getValue(), ayInput->getValue()}, {bxInput->getValue(), byInput->getValue()}, {cxInput->getValue(), cyInput->getValue()}};       
    }

    //

    bool BoxInput::init(Input input) {
        CCSize size = {unitSize.width * 2 + sideLabelSize.width, unitSize.height * 3};
        CCSize rowSize = {unitSize.width * 2 + sideLabelSize.width, unitSize.height};
        if (!ValueInput::init(size, input)) return false;

        Box box = lang::as<Box>(input.value).unwrap();
        axInput = NumberInput::create(unitSize, box.a.x, input.leadingDigits, input.trailingDigits);
        ayInput = NumberInput::create(unitSize, box.b.y, input.leadingDigits, input.trailingDigits);
        bxInput = NumberInput::create(unitSize, box.a.x, input.leadingDigits, input.trailingDigits);
        byInput = NumberInput::create(unitSize, box.b.y, input.leadingDigits, input.trailingDigits);
        widthInput = NumberInput::create(unitSize, box.width, input.leadingDigits, input.trailingDigits);       
        axInput->setEditCallback([&](auto) { this->onEdit(); });
        ayInput->setEditCallback([&](auto) { this->onEdit(); });
        bxInput->setEditCallback([&](auto) { this->onEdit(); });
        byInput->setEditCallback([&](auto) { this->onEdit(); });
        widthInput->setEditCallback([&](auto) { this->onEdit(); });
        
       
        contentNode->setLayout(SimpleColumnLayout::create());               
        contentNode->addChild(createRow(rowSize, "a", {axInput, ayInput}));  
        contentNode->addChild(createRow(rowSize, "b", {bxInput, byInput}));
        contentNode->addChild(createRow(rowSize, "width", {widthInput}));
        contentNode->updateLayout();

        return true;
    }
    void BoxInput::setValue(Value value) {
        Box box = lang::as<Box>(value).unwrap();
        axInput->setValue(box.a.x);
        ayInput->setValue(box.a.y);
        bxInput->setValue(box.b.x);
        byInput->setValue(box.b.y);
        widthInput->setValue(box.width);        
    }
    Value BoxInput::getValue() {      
        return Box{{axInput->getValue(), ayInput->getValue()}, {bxInput->getValue(), byInput->getValue()}, widthInput->getValue()};       
    }

    //

    bool TransformInput::init(Input input) {
        float w = unitSize.width * 2 + sideLabelSize.width;
        CCSize size = {w, unitSize.height * 4};
        CCSize rowSize = {w, unitSize.height};
        if (!ValueInput::init(size, input)) return false;

        Transform transform = lang::as<Transform>(input.value).unwrap();
        pxInput = NumberInput::create(unitSize, transform.position.x, input.leadingDigits, input.trailingDigits);
        pyInput = NumberInput::create(unitSize, transform.position.y, input.leadingDigits, input.trailingDigits);
        rxInput = NumberInput::create(unitSize, transform.rotation.x, input.leadingDigits, input.trailingDigits);
        ryInput = NumberInput::create(unitSize, transform.rotation.y, input.leadingDigits, input.trailingDigits);
        sxInput = NumberInput::create(unitSize, transform.scale.x, input.leadingDigits, input.trailingDigits);
        syInput = NumberInput::create(unitSize, transform.scale.y, input.leadingDigits, input.trailingDigits);
        pxInput->setEditCallback([&](auto) { this->onEdit(); });
        pyInput->setEditCallback([&](auto) { this->onEdit(); });
        rxInput->setEditCallback([&](auto) { this->onEdit(); });
        ryInput->setEditCallback([&](auto) { this->onEdit(); });
        sxInput->setEditCallback([&](auto) { this->onEdit(); });
        syInput->setEditCallback([&](auto) { this->onEdit(); });
        xToggler = CCMenuItemExt::createTogglerWithStandardSprites(1, [&](auto){ this->onEdit(); });        
        yToggler = CCMenuItemExt::createTogglerWithStandardSprites(1, [&](auto){ this->onEdit(); });             
       
        contentNode->setLayout(SimpleColumnLayout::create());               
        contentNode->addChild(createRow(rowSize, "pos", {pxInput, pyInput}));  
        contentNode->addChild(createRow(rowSize, "rot", {rxInput, ryInput}));
        contentNode->addChild(createRow(rowSize, "scale", {sxInput, syInput}));
        contentNode->addChild(createRow(rowSize, "flip", {xToggler, yToggler}));
        contentNode->updateLayout();

        xToggler->toggle(transform.flipX);
        yToggler->toggle(transform.flipY);   

        return true;
    }
    void TransformInput::setValue(Value value) {
        Transform transform = lang::as<Transform>(value).unwrap();
        pxInput->setValue(transform.position.x);
        pyInput->setValue(transform.position.y);
        rxInput->setValue(transform.rotation.x);
        ryInput->setValue(transform.rotation.y);
        sxInput->setValue(transform.scale.x);
        syInput->setValue(transform.scale.y);
        xToggler->toggle(transform.flipX);
        yToggler->toggle(transform.flipY);        
    }
    Value TransformInput::getValue() {        
        return Transform{{pxInput->getValue(), pyInput->getValue()}, {rxInput->getValue(), ryInput->getValue()}, {sxInput->getValue(), syInput->getValue()}, xToggler->m_toggled, yToggler->m_toggled};       
    }

    //

    bool ObjectIdInput::init(Input input) {
        if (!ValueInput::init(unitSize, input)) return false;
        
        menu = CCMenu::create();
        menu->setContentSize(unitSize);
        menu->setAnchorPoint({0.5, 0.5});
        contentNode->addChildAtPosition(menu, Anchor::Center);        
        setValue(input.value);       

        return true;
    }
    void ObjectIdInput::setValue(Value value) {
        if (button) {
            button->removeFromParent();
            button = nullptr;
        }
        this->value = as<ObjectId>(value).unwrap().value;
        button = CCMenuItemExt::createSpriteExtra(Base::create({unitSize.height, unitSize.height})->with(createObjectSprite(this->value)), [&](auto){
            popup = ObjectSelectPopup::create([&](int i) { this->setValue(ObjectId{i}); });
            popup->show();
        });
        menu->addChildAtPosition(button, Anchor::Center);        
        onEdit();
    }
    Value ObjectIdInput::getValue() {
        return ObjectId{value};
    }

    //

    bool ColorChannelInput::init(Input input) {
        if (!ValueInput::init(unitSize, input)) return false;

        numberInput = NumberInput::create(unitSize, lang::as<ColorChannel>(input.value).unwrap().value, 3, 0);
        numberInput->setEditCallback([&](auto) { this->onEdit(); });
        contentNode->addChildAtPosition(numberInput, Anchor::Center);

        return true;
    }
    void ColorChannelInput::setValue(Value value) {
        numberInput->setValue(lang::as<ColorChannel>(value).unwrap().value);        
    }
    Value ColorChannelInput::getValue() {
        return ColorChannel{static_cast<int>(numberInput->getValue())};
    }

    //

    bool ColorInput::init(Input input) {
        if (!ValueInput::init(unitSize, input)) return false;
        
        menu = CCMenu::create();
        menu->setContentSize(unitSize);
        menu->setAnchorPoint({0.5, 0.5});
        contentNode->addChildAtPosition(menu, Anchor::Center);        
        setValue(input.value);       

        return true;
    }
    void ColorInput::setValue(Value value) {
        if (button) {
            button->removeFromParent();
            button = nullptr;
        }        
        this->value = as<Color>(value).unwrap().to3b();
        CCSprite* sprite = CCSprite::create("square.png"_spr);
        sprite->setColor(this->value);
        button = CCMenuItemExt::createSpriteExtra(Base::create({unitSize.height, unitSize.height})->with(sprite), [&](auto){
            popup = ColorPickPopup::create(this->value);
            popup->setCallback([&](ccColor4B color) { this->setValue(Color::from4b(color)); });
            popup->show();
        });
        //TODO
        sprite->setScale(0.4);
        menu->addChildAtPosition(button, Anchor::Center);    
        onEdit();    
    }
    Value ColorInput::getValue() {
        return Color::from3b(value);
    }

    //

    bool HsvInput::init(Input input) {  
        float w = unitSize.width * 1.5 + sideLabelSize.width;
        CCSize size = {w, unitSize.height * 2};
        CCSize rowSize = {w, unitSize.height};
        if (!ValueInput::init(size, input)) return false;

        Hsv hsv = lang::as<Hsv>(input.value).unwrap();
        CCSize itemSize = {unitSize.width / 2, unitSize.height};
        hInput = NumberInput::create(itemSize, hsv.h, 3, 0);
        sInput = NumberInput::create(itemSize, hsv.s, 1, 2);
        vInput = NumberInput::create(itemSize, hsv.v, 1, 2);     
        hInput->setEditCallback([&](auto){ this->onEdit(); });
        sInput->setEditCallback([&](auto){ this->onEdit(); });
        vInput->setEditCallback([&](auto){ this->onEdit(); });  
        absSToggler = CCMenuItemExt::createTogglerWithStandardSprites(1, [&](auto){ this->onEdit(); });        
        absVToggler = CCMenuItemExt::createTogglerWithStandardSprites(1, [&](auto){ this->onEdit(); });             
       
        contentNode->setLayout(SimpleColumnLayout::create());               
        contentNode->addChild(createRow(rowSize, "hsv", {hInput, sInput, vInput}));  
        contentNode->addChild(createRow(rowSize, "abs", {absSToggler, absVToggler}));        
        contentNode->updateLayout();

        absSToggler->toggle(hsv.absS);
        absVToggler->toggle(hsv.absV);  

        return true;
    }
    void HsvInput::setValue(Value value) {
        Hsv hsv = lang::as<Hsv>(value).unwrap();
        hInput->setValue(hsv.h);
        sInput->setValue(hsv.s);
        vInput->setValue(hsv.v);            
    }
    Value HsvInput::getValue() {        
        return Hsv{hInput->getValue(), sInput->getValue(), vInput->getValue()};    
    }

    


}