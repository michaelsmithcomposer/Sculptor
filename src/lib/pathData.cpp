#include "lib/pathData.hpp"
#include "pathEditor/pathEditor.hpp"

namespace sculptor {

    PathData::PathData (bool open, const ClosedPaths& polygons, optional<Paths> paths) : open(open) {
        for (const auto& polygon : polygons) {
            polygonsD.push_back(polygon.toPathD());
        }
        if (open) {
            this->polygons = polygons;
        } else {        
            polygonsD = Union(polygonsD, FillRule::EvenOdd);            
            for (const auto& path : polygonsD) {
                this->polygons.push_back(ClosedPath(path));
            }
        }      
        if (paths) {
            this->paths = *paths;
        } else {
            for (const auto& polygon : this->polygons) {
                Path path = Path(polygon.points);
                path.points.push_back(path.points.front());
                this->paths.push_back(path);
            }
        }
        for (const auto& path : this->paths) {		
            for (const auto& point : path.points) {
                if (!std::ranges::contains(this->points, point)) {
                    this->points.push_back(point);
                }
            }
            for (const auto& edge : path.edges()) {
                if (!std::ranges::contains(this->edges, edge)) {
                    this->edges.push_back(edge);
                }
            }
        }        
        PathsD triangulation;        
        Triangulate(polygonsD, 6, triangulation);
        for (auto& t : triangulation) {
            Path path = Path(t);
            this->triangles.push_back(Triangle{path.points[0], path.points[1], path.points[2]});
        }    
        this->bounds = Path(this->points).bounds();    
    }    
    PathData PathData::create(PathEditor* editor) {
        return PathData(editor->open, {editor->spanningPath}, editor->paths);
    }
    PathData PathData::createDefault() {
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
        return PathData(false, {spanningPath}, paths);
    }

    PathData PathData::inflate(float delta) const {
        if (delta == 0 || (open && delta < 0)) return *this;
        ClosedPaths newPolygons;        
        PathsD result = open 
            ? InflatePaths(polygonsD, delta, JoinType::Round, EndType::Round, 2, 2, 0.1)
            : InflatePaths(polygonsD, delta, JoinType::Miter, EndType::Polygon);
        for (const auto& path : result) {
            newPolygons.push_back(ClosedPath(path));
        }   
        return PathData(false, newPolygons);       
    }
}