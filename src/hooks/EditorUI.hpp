#pragma once
#include <Geode/Geode.hpp>
#include "../manager.hpp"

using namespace geode::prelude;

#include <Geode/modify/EditorUI.hpp>
struct myEditorUI : Modify<myEditorUI, EditorUI> {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;
        log::info("!!!");
        return true;
    }
	CreateMenuItem* getCreateBtn(int id, int bg) {
        auto btn = EditorUI::getCreateBtn(id, bg);
        sculptor::tempCreateMenuItems().push_back(btn);
        return btn;
    }
};