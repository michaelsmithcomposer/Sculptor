#pragma once
#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace sculptor {

	inline const std::unordered_map<std::string, std::string> objectKeys = {
		{"ID", "1"},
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

	inline std::string formatHSV(const ccHSVValue& hsv) {
		return	std::to_string(hsv.h) + "a" +
			std::to_string(hsv.s) + "a" +
			std::to_string(hsv.v) + "a" +
			std::to_string(static_cast<int>(hsv.absoluteSaturation)) + "a" +
			std::to_string(static_cast<int>(hsv.absoluteBrightness));
	}

	inline std::string formatGroups(const std::vector<int>& groups) {
		if (groups.empty()) return "";

		std::string result = std::to_string(groups.front());
		for (int i = 1; i < groups.size(); i++) {
			result += "." + std::to_string(groups.at(i));
		}
		return result;
	}

	struct ObjectState {

		int ID = 1;

		CCPoint position = { 0, 0 };
		CCPoint rotation = { 0, 0 };
		CCPoint scale = { 1, 1 };
		bool flipX = false;
		bool flipY = false;

		int zLayer = 0;
		int zOrder = 0;
		int editorLayer = 0;

		int color = 1;
		int secondaryColor = 1;

		ccHSVValue hsv = { 0, 0, 0, true, true };
		ccHSVValue secondaryHsv = { 0, 0, 0, true, true };

		std::vector<int> groups;

		std::string asString() const {
			std::string str = "";

			str += objectKeys.at("ID") + "," + std::to_string(ID);

			str += "," + objectKeys.at("positionX") + "," + std::to_string(position.x);
			str += "," + objectKeys.at("positionY") + "," + std::to_string(position.y);

			if (rotation.x == rotation.y) {
				str += "," + objectKeys.at("rotation") + "," + std::to_string(-rotation.x);
			}
			else {
				str += "," + objectKeys.at("rotationX") + "," + std::to_string(-rotation.x);
				str += "," + objectKeys.at("rotationY") + "," + std::to_string(-rotation.y);
			}
			
			str += "," + objectKeys.at("scaleX") + "," + std::to_string(scale.x);
			str += "," + objectKeys.at("scaleY") + "," + std::to_string(scale.y);
			str += "," + objectKeys.at("flipX") + "," + std::to_string(flipX);
			str += "," + objectKeys.at("flipY") + "," + std::to_string(flipY);

			str += "," + objectKeys.at("zLayer") + "," + std::to_string(zLayer);
			str += "," + objectKeys.at("zOrder") + "," + std::to_string(zOrder);
			str += "," + objectKeys.at("editorLayer") + "," + std::to_string(editorLayer);

			str += "," + objectKeys.at("color") + "," + std::to_string(color);
			str += "," + objectKeys.at("secondaryColor") + "," + std::to_string(secondaryColor);
			str += "," + objectKeys.at("hsv") + "," + formatHSV(hsv);
			str += "," + objectKeys.at("secondaryHsv") + "," + formatHSV(secondaryHsv);

			str += "," + objectKeys.at("enableHsv") + "," + "1";

			if (!groups.empty()) str += "," + objectKeys.at("groups") + "," + formatGroups(groups);

			return str;
		}	
		GameObject* create() {
			auto arr = LevelEditorLayer::get()->createObjectsFromString(asString(), true, true);
			return CCArrayExt<GameObject*>(arr).front();
		}

	};
	using ObjectStates = std::vector<ObjectState>;

	inline std::string objectStatesAsString(const ObjectStates& objects) {
		if (objects.empty()) return "";

		std::string result = objects.front().asString();
		for (int i = 1; i < objects.size(); i++) {
			result += ";" + objects.at(i).asString();
		}
		return result;
	}

}

template <>
struct fmt::formatter<sculptor::ObjectState> {
	constexpr auto parse(fmt::format_parse_context& ctx) {
		return ctx.begin();
	}

	auto format(const sculptor::ObjectState& obj, fmt::format_context& ctx) const {
		fmt::format_to(ctx.out(),
			"ID: {}\n"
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
			obj.ID,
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