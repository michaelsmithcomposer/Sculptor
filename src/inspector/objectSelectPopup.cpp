#include "objectSelectPopup.hpp"
#include "manager.hpp"

namespace sculptor {

    bool ObjectSelectPopup::init(std::function<void(int)> callback) {
        if (!Popup::init(size)) return false;        

        this->callback = callback;

        m_bgSprite->setVisible(false);
        auto bg = Base::create(size, Colors::dark);
        m_mainLayer->addChildAtPosition(bg, Anchor::Center);

        bg->contentNode->setLayout(SimpleColumnLayout::create());

        NineSlice* titleRow = roundedRect({size.width, rowHeight}, Colors::shadow, "shadow_inner.png"_spr);             
        CCMenu* titleMenu = CCMenu::create();
        titleMenu->setContentSize(titleRow->getContentSize());       
        titleMenu->setLayout(SimpleRowLayout::create()->setMainAxisAlignment(MainAxisAlignment::End)->setCrossAxisScaling(AxisScaling::Scale)->setMinRelativeScale(nullopt)->setPadding(Padding{3, 3, 3, 3}));
        titleRow->addChildAtPosition(titleMenu, Anchor::Center);

        CCNode* mainRow = CCNode::create();
        mainRow->setContentSize({size.width, size.height - rowHeight});
        mainRow->setLayout(SimpleRowLayout::create());

        bg->contentNode->addChild(titleRow);
        bg->contentNode->addChild(mainRow);
        bg->contentNode->updateLayout();

        NineSlice* tabColumn = roundedRect({tabColumnWidth, mainRow->getContentHeight()}, Colors::shadow, "shadow_inner.png"_spr);         
        tabMenu = CCMenu::create();
        tabMenu->setContentSize(tabColumn->getContentSize());        
        tabMenu->setLayout(ColumnLayout::create()->setGrowCrossAxis(true)->setGap(0)->setPadding(Padding::horizontal(4)));
        tabColumn->addChildAtPosition(tabMenu, Anchor::Center);

        CCNode* mainNode = CCNode::create();
        mainNode->setContentSize({size.width - tabColumnWidth, mainRow->getContentHeight()});
        mainNode->setLayout(SimpleRowLayout::create());

        mainRow->addChild(tabColumn);
        mainRow->addChild(mainNode);
        mainRow->updateLayout();
        
        leftColumn = CCMenu::create();
        leftColumn->setContentSize({arrowColumnWidth, mainNode->getContentHeight()});     
        leftColumn->setLayout(SimpleColumnLayout::create()->setMainAxisAlignment(MainAxisAlignment::Center)->setMainAxisScaling(AxisScaling::Scale)->setMinRelativeScale(nullopt)->setPadding(Padding{4, 0, 0, 0}));
            
        rightColumn = CCMenu::create();
        rightColumn->setContentSize({arrowColumnWidth, mainNode->getContentHeight()});    
        rightColumn->setLayout(SimpleColumnLayout::create()->setMainAxisAlignment(MainAxisAlignment::Center)->setMainAxisScaling(AxisScaling::Scale)->setMinRelativeScale(nullopt)->setPadding(Padding{0, 0, 4, 0}));       

        NineSlice* mainColumn = roundedRect({mainNode->getContentWidth() - arrowColumnWidth * 2, mainNode->getContentHeight()}, Colors::shadow, "shadow_inner.png"_spr); 
        mainMenu = CCMenu::create();
        mainMenu->setContentSize(mainColumn->getContentSize());
        mainMenu->setLayout(RowLayout::create()->setGrowCrossAxis(true)->setGap(0));
        mainColumn->addChildAtPosition(mainMenu, Anchor::Center);

        mainNode->addChild(leftColumn);
        mainNode->addChild(mainColumn);
        mainNode->addChild(rightColumn);
        mainNode->updateLayout();

        label = Label::create("Select Object", "bigFont.fnt");
        label->setScale(0.475);
        titleRow->addChildAtPosition(label, Anchor::Center, {0, 1});        
        titleMenu->addChild(createMenuWithToggler({18, 18}, Base::create({18, 18})->with(CCSprite::create("star_big.png"_spr)), Base::create({18, 18})->with(CCSprite::create("star_black.png"_spr)), [this](auto) { this->setFavourites = !this->setFavourites; updateUI(); }));        
        titleMenu->updateLayout();      
        
        updateUI();        

        return true;
    }     

    void ObjectSelectPopup::updateUI() {
        label->setString(setFavourites ? "Set Favourites" : "Select Object");

        tabMenu->removeAllChildren();
        for (int i = 12; i >= -1 ; i--) {            
            ccColor4F color = (i == tab) ? Colors::selection : ((i == -1) ? Colors::favourites : Colors::light);
            tabMenu->addChild(CCMenuItemExt::createSpriteExtra(Base::create(itemSize, color)->with(thumbnailSpriteFromTab(i)), [this, i](auto) { 
                this->tab = i; 
                this->page = 0;
                this->updateUI();
            }));
        }
        tabMenu->updateLayout();

        vector<int> tabObjects = manager()->objectsFromTab(tab);

        leftColumn->removeAllChildren();
        if (page > 0) {
            leftButton = CCMenuItemExt::createSpriteExtraWithFrameName("GJ_arrow_03_001.png", 1, [this](auto) {
                this->page--;
                this->updateUI();
            });
            leftColumn->addChild(leftButton);
            leftColumn->updateLayout();
        }

        rightColumn->removeAllChildren();
        if ((page + 1) * itemsPerPage < tabObjects.size()) {
            CCSprite* rightSprite = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
            rightSprite->setFlipX(true);
            rightButton = CCMenuItemExt::createSpriteExtra(rightSprite, [this](auto) {
                this->page++;
                this->updateUI();
            });
            rightColumn->addChild(rightButton);
            rightColumn->updateLayout();
        }

        mainMenu->removeAllChildren();        
        vector<int> favourites = Mod::get()->getSavedValue<vector<int>>("favourite-objects", {});
        for (int i = page * itemsPerPage; i < (page + 1) * itemsPerPage; i++) {
            if (i < tabObjects.size()) {
                int id = tabObjects[i];
                ccColor4F color = (std::ranges::contains(favourites, id)) ? Colors::favourites : (setFavourites ? Colors::selection : Colors::light);
                mainMenu->addChild(CCMenuItemExt::createSpriteExtra(Base::create(itemSize, color)->with(createObjectSprite(id)), [this, id](auto) { 
                    if (this->setFavourites) {
                        this->toggleFavouriteObject(id);
                        this->updateUI();
                    } else {
                        this->callback(id);
                        this->onClose(nullptr);
                    }
                }));
            }            
        }
        mainMenu->updateLayout();
    }
    
    void ObjectSelectPopup::toggleFavouriteObject(int id) {
        vector<int> objects = Mod::get()->getSavedValue<vector<int>>("favourite-objects", {});
        if (std::ranges::contains(objects, id)) {
            std::erase(objects, id);
        } else {
            objects.push_back(id);
        }
        Mod::get()->setSavedValue("favourite-objects", objects);
    } 

}