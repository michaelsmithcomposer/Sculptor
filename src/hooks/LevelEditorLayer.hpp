#pragma once
#include"lib/utilities.hpp"
#include "manager.hpp"



#include <Geode/modify/LevelEditorLayer.hpp>
class $modify(LevelEditorLayer) {
	bool init(GJGameLevel* level, bool noUI) {
		if (!LevelEditorLayer::init(level, noUI)) return false;
			
		addChild(sculptor::Manager::create());

		return true;
	}

	
};

