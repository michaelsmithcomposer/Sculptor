#include "pathData.hpp"
#include "pathEditor.hpp"

namespace sculptor {

    PathData::PathData (bool open, const Paths& paths, const ClosedPath& spanningPath, PathEffects effects) {                      
        PathsD unionResult;
        PathsD spanningPathsD = { spanningPath.toPathD() };
        if (!open) {				
            unionResult = InflatePaths(Union(spanningPathsD, FillRule::EvenOdd), effects.inflate, JoinType::Miter, EndType::Polygon);					
        } else if (effects.inflate > 0) {
            unionResult = Union(InflatePaths(spanningPathsD, effects.inflate, JoinType::Round, EndType::Round, 2, 2, 0.1), FillRule::EvenOdd);
        } 
        for (const auto& path : unionResult) {
            this->polygons.push_back(ClosedPath(path));
        }
        if (effects.inflate == 0) {
            this->paths = paths;			
        }
        else {
            for (const auto& closedPath : this->polygons) {							
                auto path = Path(closedPath.points);
                path.points.push_back(closedPath.points.front());
                this->paths.push_back(path);			
            }
        }
        for (const auto& path : this->paths) {		
            for (const auto& point : path.points) {
                if (!std::ranges::contains(this->vertices, point)) {
                    this->vertices.push_back(point);
                }
            }
            for (const auto& edge : path.edges()) {
                if (!std::ranges::contains(this->edges, edge)) {
                    this->edges.push_back(edge);
                }
            }
        }
        PathsD source;
        PathsD triangulation;
        for (const auto& path : this->polygons) {
            source.push_back(path.toPathD());
        }
        Triangulate(source, 6, triangulation);
        for (auto& triangle : triangulation) {
            this->triangles.push_back(ClosedPath(triangle));
        }            
    }
    PathData PathData::create(PathEditor* editor, PathEffects effects) {
        return PathData(editor->open, editor->paths, editor->spanningPath, effects);
    }
    PathData PathData::createDefault(PathEffects effects) {
        Paths paths = {
            Path({ccp(30, 0), ccp(43, 0), ccp(48.2533, 0.832), ccp(52.9923, 3.2467), ccp(56.7533, 7.0077), ccp(59.168, 11.7467), ccp(60, 17), ccp(60, 30)}),
            Path({ccp(60, 30), ccp(60, 43), ccp(59.168, 48.2533), ccp(56.7533, 52.9923), ccp(52.9923, 56.7533), ccp(48.2533, 59.168), ccp(43, 60), ccp(30, 60)}),
            Path({ccp(30, 60), ccp(17, 60), ccp(11.7467, 59.168), ccp(7.0077, 56.7533), ccp(3.2467, 52.9923), ccp(0.832, 48.2533), ccp(0, 43), ccp(0, 30)}),
            Path({ccp(0, 30), ccp(0, 17), ccp(0.832, 11.7467), ccp(3.2467, 7.0077), ccp(7.0077, 3.2467), ccp(11.7467, 0.832), ccp(17, 0), ccp(30, 0)})
        };
        ClosedPath spanningPath = ClosedPath({
            ccp(30, 0), ccp(43, 0), ccp(48.2533, 0.832), ccp(52.9923, 3.2467), ccp(56.7533, 7.0077), ccp(59.168, 11.7467), ccp(60, 17), ccp(60, 30), 
            ccp(60, 43), ccp(59.168, 48.2533), ccp(56.7533, 52.9923), ccp(52.9923, 56.7533), ccp(48.2533, 59.168), ccp(43, 60), ccp(30, 60), 
            ccp(17, 60), ccp(11.7467, 59.168), ccp(7.0077, 56.7533), ccp(3.2467, 52.9923), ccp(0.832, 48.2533), ccp(0, 43), 
            ccp(0, 30), ccp(0, 17), ccp(0.832, 11.7467), ccp(3.2467, 7.0077), ccp(7.0077, 3.2467), ccp(11.7467, 0.832), ccp(17, 0)
        });
        return PathData(false, paths, spanningPath, effects);
    }
}