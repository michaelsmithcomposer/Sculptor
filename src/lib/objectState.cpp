#include "objectState.hpp"
#include "lib/utilities.hpp"
#include "lib/geometry.hpp"
#include "manager.hpp"

namespace sculptor {

    std::string formatHSV(const ccHSVValue& hsv) {
		return	std::to_string(hsv.h) + "a" +
			std::to_string(hsv.s) + "a" +
			std::to_string(hsv.v) + "a" +
			std::to_string(static_cast<int>(hsv.absoluteSaturation)) + "a" +
			std::to_string(static_cast<int>(hsv.absoluteBrightness));
	}

	std::string formatGroups(const std::vector<int>& groups) {
		if (groups.empty()) return "";

		std::string result = std::to_string(groups.front());
		for (int i = 1; i < groups.size(); i++) {
			result += "." + std::to_string(groups.at(i));
		}
		return result;
	}

	std::string ObjectState::asString() const {
		std::string str = "";

		str += objectKeys.at("id") + "," + std::to_string(id);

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
		str += "," + objectKeys.at("hsv") + "," + formatHSV(hsv);
		str += "," + objectKeys.at("secondaryColor") + "," + std::to_string(secondaryColor);			
		str += "," + objectKeys.at("secondaryHsv") + "," + formatHSV(secondaryHsv);

		str += "," + objectKeys.at("enableHsv") + "," + "1";

		if (!groups.empty()) str += "," + objectKeys.at("groups") + "," + formatGroups(groups);

		return str;
	}	

	std::string objectStatesAsString(const ObjectStates& objects) {
		if (objects.empty()) return "";

		std::string result = objects.front().asString();
		for (int i = 1; i < objects.size(); i++) {
			result += ";" + objects.at(i).asString();
		}
		return result;
	}

	CCNode* renderObjectStates(ObjectStates& objects) {  
		auto layer = LevelEditorLayer::get();
		auto objectLayer = layer->m_objectLayer;
		auto winSize = CCDirector::get()->getWinSize();

		//auto nearby = layer->objectsInRect(CCRect{-objectLayer->getPositionX(), -objectLayer->getPositionY(), winSize.width, winSize.height}, false);
		auto nearby = layer->getAllObjects();		
		
		Path positions;	
		for (auto& o : objects) {			
			positions.points.push_back(o.position);			
		}   
		CCPoint centroid = positions.centroid();

		vector<GameObject*> created;
		Path path;
		for (auto o : objects) {
			o.position -= centroid;
			o.position += objectLayer->convertToNodeSpace(winSize / 2);
			auto object = o.create();	
			CCRect rect = object->getObjectRect();
			CCPoint position = object->getPosition();
			path.points.push_back(position + rect.size / 2);			
			path.points.push_back(position - rect.size / 2);						
			created.push_back(object); 
		}   
		layer->updateVisibility(0);

		for (auto& o : CCArrayExt<GameObject*>(nearby)) {
			o->setVisible(false);
		}
		for (auto& o : created) {
			o->setVisible(true);
		}

		CCRect bounds = path.bounds();								
		
		auto position = objectLayer->getPosition();	
		auto scale = objectLayer->getScale();	
		auto grid = layer->m_drawGridLayer->isVisible();
		objectLayer->setScale(1);
		auto offset = objectLayer->convertToWorldSpace(bounds.origin);	
		objectLayer->setPosition(position - offset);				
		layer->m_drawGridLayer->setVisible(false);			

		auto renderTexture = CCRenderTexture::create(bounds.size.width, bounds.size.height);   
		renderTexture->beginWithClear(0, 0, 0, 0); 
		objectLayer->visit();        
        renderTexture->end();
		
		objectLayer->setPosition(position);
		objectLayer->setScale(scale);
		layer->m_drawGridLayer->setVisible(grid);

		for (auto& o : CCArrayExt<GameObject*>(nearby)) {
			o->setVisible(true);
		}
		
		for (auto& o : created) {
			layer->removeObject(o, true);
		}
		
        return trimRenderTexture(renderTexture);
	}

}