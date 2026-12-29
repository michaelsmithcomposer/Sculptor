#include "pathEditor.hpp"
#include "pathNode.hpp"
#include "splineHandle.hpp"
#include "manager.hpp"

namespace sculptor {

    PathEditor* PathEditor::createDefault(bool open, CCPoint position) {
        auto editor = PathEditor::create(open);

        PathNode* a = editor->addNode(Type::Vertex, position + CCPoint{-30, -30}, false);
        PathNode* b = editor->addNode(Type::Vertex, position + CCPoint{30, -30}, false);
        PathNode* c = editor->addNode(Type::Vertex, position + CCPoint{30, 30}, false);
        PathNode* d = editor->addNode(Type::Vertex, position + CCPoint{-30, 30}, false);

        editor->root = a;

        a->connectChild(b);
        b->connectChild(c);
        c->connectChild(d);
        if (!open) d->connectChild(a);

        editor->onEdit();
        
        return editor;
    }

    void PathEditor::setActive(bool active) {
        this->active = active;        
        for (const auto& node : nodes) { 
            node->active = active;
            node->setVisible(active);
        }
        onEdit();
    }
    void PathEditor::swapActive() {
        setActive(!active);
    }
    void PathEditor::transformPath(CCAffineTransform transform) {
        log::info("transformPath - a:{}, b:{}, c:{}, d:{}, tx:{}, ty:{}", transform.a, transform.b, transform.c, transform.d, transform.tx, transform.ty);
        for (auto& node : nodes) {
			node->setPosition(CCPointApplyAffineTransform(node->getPosition(), transform));
            CCAffineTransform splineTransform = transform;
            splineTransform.tx = 0;
            splineTransform.ty = 0;
            if (node->spline) {
                node->inSplineHandle->setPosition(CCPointApplyAffineTransform(node->inSplineHandle->getPosition(), splineTransform));
                node->outSplineHandle->setPosition(CCPointApplyAffineTransform(node->outSplineHandle->getPosition(), splineTransform));
            }
		}
		onEdit();
    }   
    void PathEditor::setQuality(float quality) {
        this->quality = quality;
        onEdit();
    }

    CCRect PathEditor::bounds() {        
        Path path;
        for (const auto& node : nodes) {
            path.points.push_back(node->getPosition());
            if (node->spline) {
                path.points.push_back(convertToNodeSpace(node->splineNode->convertToWorldSpace(node->inSplineHandle->getPosition())));
                path.points.push_back(convertToNodeSpace(node->splineNode->convertToWorldSpace(node->outSplineHandle->getPosition()))); 
            }            
        }
        return path.bounds();
    }

    bool PathEditor::init(bool open) {
        if (!CallbackLayer::init({0, 0}, 0, false, true)) return false;        
       
        this->open = open;
        drawNode = CCDrawNode::create();
        drawNode->setBlendFunc({ GL_ONE_MINUS_DST_COLOR, GL_ONE_MINUS_SRC_COLOR });
        addChild(drawNode);

        claimTouch = [this](CCTouch* touch, auto) { return this->onTouch(touch); };    
        

        return true;
    }
    
    void PathEditor::onEdit() {
        drawNode->clear();
        paths.clear();
        spanningPath.points.clear();              
        float scale = inverseEditorScale();        
        for (const auto& segment : segments()) {
            Path path = approximateSegment(segment);
            paths.push_back(path);
            Path controlPath;
            for (const auto& node : segment) {
                controlPath.points.push_back(node->getPosition());
            }  
            if (active) {
                if (controlPath.points.size() > 2) drawDashedPath(drawNode, controlPath, 4 * scale, 0.35, 0.25 * scale, { 1, 1, 1, 1 });
                drawPath(drawNode, path, 0.25 * scale, { 1, 1, 1, 1 });
            }                           
        }
        approximateSpanningPath(spanningPath);         
        for (const auto& node : nodes) {            
            if (active && node->type == Type::Vertex && node->spline) {      
                CCPoint in = convertToNodeSpace(node->splineNode->convertToWorldSpace(node->inSplineHandle->getPosition()));
                CCPoint out = convertToNodeSpace(node->splineNode->convertToWorldSpace(node->outSplineHandle->getPosition()));                                        
                drawDashedPath(drawNode, Path({in, out}), 4 * scale, 0.35, 0.25 * scale, { 1, 1, 1, 1 });
            }
        }
        PathEditedEvent(this).send();
    }

    bool PathEditor::onTouch(CCTouch *touch) {
        if (!active) return false;

        CCPoint position = manager()->editorNode->convertTouchToNodeSpace(touch);       
			
        PathNode* bestControlNode = nullptr;
        float bestControlDistance = 6;

        PathNode* bestVertexNode = nullptr;
        float bestVertexDistance = 6;
        CCPoint bestVertexProjection = { 0, 0 };

        auto s = segments();
        for (int i = 0; i < s.size(); i++) {
            auto nodes = s.at(i);
            for (int j = 1; j < nodes.size(); j++) {
                PathNode* a = nodes.at(j - 1);
                PathNode* b = nodes.at(j);
                auto edge = Line{ a->getPosition(), b->getPosition() };
                float d = position.getDistance(edge.projectionOf(position));
                if (d < bestControlDistance) {
                    bestControlNode = a;
                    bestControlDistance = d;
                }
            }		

            auto approximation = approximateSegment(nodes);
            for (const auto& edge : approximation.edges()) {
                auto projection = edge.projectionOf(position);
                float d = position.getDistance(projection);
                if (d < bestVertexDistance) {
                    bestVertexNode = nodes.front();
                    bestVertexDistance = d;
                    bestVertexProjection = projection;
                }
            }
        }

        if (bestControlNode && bestVertexNode) {  
                 
            if (ctrlPressed()) {
                onTouchedControlPath(bestControlNode, position);
                return true;
            }
            else {
                onTouchedPath(bestVertexNode, position, bestVertexProjection);
                return true;
            }				
        }
        if (bestControlNode) {                 
            onTouchedControlPath(bestControlNode, position);
            return true;
        }
        if (bestVertexNode) {                     
            onTouchedPath(bestVertexNode, position, bestVertexProjection);
            return true;
        }

        return false;
    }
    void PathEditor::onTouchedPath(PathNode* nearestNode, CCPoint position, CCPoint projection) {
        vector<PathNode*> segment = nearestNode->parentSegment();
        PathNode* parent = segment.back();
        Path path;
        for (const auto& node : segment) {
            path.points.push_back(node->getPosition());
        }
        for (auto& node : segment) {
            if (node->type == Type::Control) {
                removeNode(node, false);
            }
        }
        PathNode* newNode = addNode(Type::Vertex, position, false, true);
        if (altPressed()) {
            newNode->connectChild(nearestNode);
            parent->connectChild(newNode);
        } else {
            auto curve = BezierCurve(path.points);           
            auto t = *curve.approximate(quality).inverseLerp(projection);
            auto [l, r] = curve.split(t);            
            PathNode* lPre = nearestNode;
			PathNode* rPre = newNode;
			for (int i = 1; i < l.points.size() - 1; i++) {
				auto lNode = addNode(Type::Control, l.points.at(i), false);
				lNode->connectChild(lPre);
				lPre = lNode;
				auto rNode = addNode(Type::Control, r.points.at(i), false);
				rNode->connectChild(rPre);
				rPre = rNode;
			}
			newNode->connectChild(lPre);
			parent->connectChild(rPre);
        }        
        onEdit();
    }
    void PathEditor::onTouchedControlPath(PathNode* nearestNode, CCPoint position) {        
		PathNode* parent = nearestNode->parent;
		nearestNode->disconnectFromParent();
		PathNode* node = addNode(Type::Control, position, false, true);
		parent->connectChild(node);
		node->connectChild(nearestNode);        
        onEdit();		
	}

    PathNode* PathEditor::addNode(PathNode::Type type, CCPoint position, bool doCallback, bool drag) {
        PathNode* node = PathNode::create(this, type, position);
        addChild(node);
        nodes.push_back(node);
        if (drag) {
            dragListener = TouchMovedEvent().listen([this, node](CCTouch* touch) {
                CCPoint prev = node->getParent()->convertToWorldSpace(node->getPosition());
                CCPoint position = node->getParent()->convertToNodeSpace(prev + touch->getDelta());			
                node->setPosition(position);
                onEdit();
            });
            manager()->scheduleForNextTouchEnded([this](auto, auto) {
                this->dragListener.destroy();
            });
        }
        if (doCallback) onEdit();
        return node;
    }
    PathNode* PathEditor::addBranch(PathNode* parent) {               
        PathNode* node = addNode(Type::Vertex, parent->getPosition(), false, true);
        parent->connectChild(node);
        parent->cancelDrag();
        onEdit();
        return node;
    }
    void PathEditor::removeNode(PathNode* node, bool doCallback) {
        PathNode* parent = node->parent;
        vector<PathNode*> segment = node->parentSegment();

        if (open && node == root) return;

        if (node->type == Type::Control) {            
            if (parent) node->disconnectFromParent();
            if (!node->children.empty()) {
                PathNode* child = node->children.front();
                child->disconnectFromParent();
                if (parent) parent->connectChild(child);
            }                    
        } else {
            switch (node->children.size()) {
                case 0: {
                    for (auto& n : segment) {
                        if (n->type == Type::Control) removeNode(n, false);
                    }
                    node->disconnectFromParent();                    
                    break;
                }
                case 1: {
                    PathNode* newParent = segment.back();
                    PathNode* child = node->children.front()->nextVertex();
                    vector<PathNode*> childSegment = child->parentSegment();
                    for (auto& n : segment) {
                        if (n->type == Type::Control) {
                            removeNode(n, false);
                        }
                    }
                    for (auto& n : childSegment) {
                        if (n->type == Type::Control) {
                            removeNode(n, false);
                        }
                    }
                    node->disconnectFromParent();
                    child->disconnectFromParent();
                    newParent->connectChild(child);
                    if (node == root) root = child;                                       
                    break;
                }
                default: {
                    PathNode* newParent = segment.back();
                    segment.at(segment.size() - 2)->disconnectFromParent();
                    vector<PathNode*> descendants = node->descendants();
                    for (auto& n : descendants) {
                        std::erase(nodes, n);
                        n->removeFromParent();  
                    }                     
                }
            }
        }
        std::erase(nodes, node);
        node->removeFromParent(); 
        if (doCallback) onEdit();
    } 
    void PathEditor::convertNode(PathNode* node) {
        if (open) {
            if (node == root) return;
            if (node->type == Type::Vertex) {
                if (node->children.size() == 1) {
                    node->swapType();
                }
            } else {
                node->swapType();
            }
        } else {
            if (node == root) {
                root = node->children.front()->nextVertex();
            }
            node->swapType();
        }
    }
    int PathEditor::nodeId(PathNode* node) {
        for (int i = 0; i < nodes.size(); i++) {
            if (node == nodes[i]) return i;
        }
        return -1;
    }

    vector<vector<PathNode*>> PathEditor::segments() {
        vector<vector<PathNode*>> result;
        for (const auto& node : nodes) {
            vector<PathNode*> segment = node->parentSegment();
            if (!segment.empty()) result.push_back(segment);
        }
        return result;
    }
  

    Path PathEditor::approximateSegment(vector<PathNode*> segment) {                         
        CCPoint start = segment.front()->getPosition();
        CCPoint end = segment.back()->getPosition();
        Path path;        
        path.points.push_back(start);
        if (segment.front()->spline) path.points.push_back(start + segment.front()->outSplineHandle->getPosition());
        for (const auto& node : segment) {           
            if (node->type == Type::Control) path.points.push_back(node->getPosition());
        }
        if (segment.back()->spline) path.points.push_back(end + segment.back()->inSplineHandle->getPosition());
        path.points.push_back(end);
        return BezierCurve(path.points).approximate(quality);        
    }
    void PathEditor::approximateSpanningPath(Path& result, PathNode* origin) {         
        if (!origin) origin = root;
        if (open) {            
            for (auto& child : origin->children) {
                PathNode* vertex = child->nextVertex();
                Path approx = approximateSegment(vertex->parentSegment());
                auto reversed = approx;
                std::ranges::reverse(reversed.points);
                for (int i = 0; i < reversed.points.size() - 1; i++) result.points.push_back(reversed.points[i]);
                approximateSpanningPath(result, vertex);
                for (int i = 0; i < approx.points.size() - 1; i++) result.points.push_back(approx.points[i]);
            }
        } else {            
            PathNode* node = origin;
            do {               
                node = node->children.front()->nextVertex();                
                Path approx = approximateSegment(node->parentSegment());             
                std::ranges::reverse(approx.points);
                for (int i = 0; i < approx.points.size() - 1; i++) result.points.push_back(approx.points[i]);
            } while (node != origin);
        }        
    }

    matjson::Value PathEditor::toJson() {
        log::info("----------------------");
        for (const auto& n : nodes) {
            log::info("{}", n->getPosition());
        }
        vector<matjson::Value> nodeValues;       
        for (const auto& node : nodes) {
            auto value = matjson::makeObject({
                {"position", node->getPosition()}, 
                {"parent", nodeId(node->parent)}, 
                {"vertex", node->type == Type::Vertex}, 
                {"spline", node->spline},               
            });
            if (node->spline) {
                value.set("inSplinePosition", node->inSplineHandle->getPosition());
                value.set("outSplinePosition", node->outSplineHandle->getPosition());
            }           
            nodeValues.push_back(value);           
        }
        return matjson::makeObject({{"open", open}, {"nodes", nodeValues}});
    }
    Result<PathEditor*> PathEditor::fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(bool open, value["open"].as<bool>());   
        auto editor = PathEditor::create(open);
        vector<int> parents;        
        for (const auto& node : value["nodes"]) {            
            GEODE_UNWRAP_INTO(CCPoint position, node["position"].as<CCPoint>());
            GEODE_UNWRAP_INTO(int parent, node["parent"].as<int>());      
            GEODE_UNWRAP_INTO(bool vertex, node["vertex"].as<bool>());
            GEODE_UNWRAP_INTO(bool spline, node["spline"].as<bool>());      
            PathNode* n = editor->addNode(vertex ? Type::Vertex : Type::Control, position, false);   
            n->setSpline(spline);    
            if (spline) {
                GEODE_UNWRAP_INTO(CCPoint inSplinePosition, node["inSplinePosition"].as<CCPoint>());
                GEODE_UNWRAP_INTO(CCPoint outSplinePosition, node["outSplinePosition"].as<CCPoint>());
                n->inSplineHandle->setPosition(inSplinePosition);
                n->outSplineHandle->setPosition(outSplinePosition);
            }          
            parents.push_back(parent);          
        }   
        int root = 0;   
        for (int i = 0; i < parents.size(); i++) {
            int parent = parents[i];
            if (parent >= 0) {
                editor->nodes[parent]->connectChild(editor->nodes[i]);
            } else {
                root = i;
            }
        }
        editor->root = editor->nodes[root];
        editor->setActive(false);   
           
        return Ok(editor);
    }
   




}