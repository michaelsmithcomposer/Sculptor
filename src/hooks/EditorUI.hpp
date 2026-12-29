#pragma once
#include"lib/utilities.hpp"
#include "manager.hpp"

#include <Geode/modify/EditorUI.hpp>
struct myEditorUI : Modify<myEditorUI, EditorUI> {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;        
        return true;
    }
	CreateMenuItem* getCreateBtn(int id, int bg) {
        auto btn = EditorUI::getCreateBtn(id, bg);
        sculptor::tempCreateMenuItems().push_back(btn);
        return btn;
    }
};