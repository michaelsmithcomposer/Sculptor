#pragma once
#include "lib/utilities.hpp"
#include "lib/geometry.hpp"

namespace sculptor {

    class PathEditor;    

    struct PathData {        

        PathData() = default;
        PathData (bool open, const ClosedPaths& polygons, optional<Paths> paths = nullopt);
        static PathData create(PathEditor* editor);
        static PathData createDefault();

        PathData inflate(float delta) const;

        bool open = false;          
        ClosedPaths polygons;
        PathsD polygonsD;
        Paths paths;
        CCPoints points;
        Lines edges;
        Triangles triangles;
        CCRect bounds;

        bool operator==(const PathData&) const { return false; }
    };

}