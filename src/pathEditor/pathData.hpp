#pragma once
#include "lib/utilities.hpp"
#include "lib/geometry.hpp"

namespace sculptor {

    class PathEditor;    

    struct PathData {        

        PathData (bool open, const Paths& paths, const ClosedPath& spanningPath);
        static PathData create(PathEditor* editor);
        static PathData createDefault();

        CCPoints vertices;
        Lines edges;
        Paths paths;
        ClosedPaths polygons;
        ClosedPaths triangles;
    };

}