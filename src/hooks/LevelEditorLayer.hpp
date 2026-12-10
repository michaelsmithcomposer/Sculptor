#pragma once
#include <Geode/Geode.hpp>
#include "../manager.hpp"

using namespace geode::prelude;

#include <Geode/modify/LevelEditorLayer.hpp>
class $modify(LevelEditorLayer) {
	bool init(GJGameLevel* level, bool noUI) {
		if (!LevelEditorLayer::init(level, noUI)) return false;
			
		addChild(sculptor::Manager::create());

		return true;
	}
};