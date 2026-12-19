#pragma once
#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace sculptor {

	inline const std::unordered_map<std::string, std::string> objectKeys = {
		{"id", "1"},
		{"positionX", "2"},
		{"positionY", "3"},
		{"rotation", "6"},
		{"rotationX", "132"},
		{"rotationY", "131"},
		{"scaleX", "128"},
		{"scaleY", "129"},
		{"flipX", "4"},
		{"flipY", "5"},
		{"zLayer", "24"},
		{"zOrder", "25"},
		{"editorLayer", "20"},
		{"color", "21"},
		{"secondaryColor", "22"},
		{"hsv", "43"},
		{"secondaryHsv", "44"},
		{"enableHsv", "41"},
		{"groups", "57"}
	};

	std::string formatHSV(const ccHSVValue& hsv);
	std::string formatGroups(const std::vector<int>& groups);

	struct ObjectState {

		int id = 1;

		CCPoint position = { 0, 0 };
		CCPoint rotation = { 0, 0 };
		CCPoint scale = { 1, 1 };
		bool flipX = false;
		bool flipY = false;

		int zLayer = 0;
		int zOrder = 0;
		int editorLayer = 0;

		int color = 1;
		ccHSVValue hsv = { 0, 0, 0, true, true };
		int secondaryColor = 1;
		ccHSVValue secondaryHsv = { 0, 0, 0, true, true };

		std::vector<int> groups;

		std::string asString() const;
		GameObject* create() {
			auto arr = LevelEditorLayer::get()->createObjectsFromString(asString(), true, true);
			return CCArrayExt<GameObject*>(arr).front();
		}

	};
	using ObjectStates = std::vector<ObjectState>;

	std::string objectStatesAsString(const ObjectStates& objects);

	CCNode* renderObjectStates(ObjectStates& objects);

}

template <>
struct fmt::formatter<sculptor::ObjectState> {
	constexpr auto parse(fmt::format_parse_context& ctx) {
		return ctx.begin();
	}

	auto format(const sculptor::ObjectState& obj, fmt::format_context& ctx) const {
		fmt::format_to(ctx.out(),
			"id: {}\n"
			"position: {}\n"
			"rotation: {}\n"
			"scale: {}\n"				
			"flipX: {}\n"
			"flipY: {}\n"
			"zLayer: {}\n"
			"zOrder: {}\n"
			"editorLayer: {}\n"
			"color: {}\n"
			"secondaryColor: {}\n"					
			,
			obj.id,
			obj.position,			
			obj.rotation,		
			obj.scale,			
			obj.flipX,
			obj.flipY,
			obj.zLayer,
			obj.zOrder,
			obj.editorLayer,
			obj.color,
			obj.secondaryColor			
		);
		return ctx.out();
	}
};