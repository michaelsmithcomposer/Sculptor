#pragma once
#include "lib/utilities.hpp"
#include "lib/geometry.hpp"

namespace sculptor {

    class PathEditor;

    struct PathEffects {
        float inflate;
    };

    struct PathData {        

        PathData (bool open, const Paths& paths, const ClosedPath& spanningPath, PathEffects effects);
        static PathData create(PathEditor* editor, PathEffects effects);
        static PathData createDefault(PathEffects effects);

        CCPoints vertices;
        Lines edges;
        Paths paths;
        ClosedPaths polygons;
        ClosedPaths triangles;
    };

}