#pragma once
#include"lib/utilities.hpp"
#include "manager.hpp"

#include <Geode/modify/EditorPauseLayer.hpp>
class $modify(MyEditorPauseLayer, EditorPauseLayer) {
    void onSave(CCObject* sender) {
        sculptor::manager()->onEditorSave();
        EditorPauseLayer::onSave(sender);
    }
    void onSaveAndExit(CCObject* sender) {
        sculptor::manager()->onEditorSave();
        sculptor::manager()->onEditorExit();
        EditorPauseLayer::onSaveAndExit(sender);
    }
    void onSaveAndPlay(CCObject* sender) {
        sculptor::manager()->onEditorSave();
        sculptor::manager()->onEditorExit();
        EditorPauseLayer::onSaveAndPlay(sender);
    }
};