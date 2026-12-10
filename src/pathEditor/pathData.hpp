#pragma once
#include "lib/utilities.hpp"
#include "lib/geometry.hpp"

namespace sculptor {

    struct PathData {
        CCPoints vertices;
        Lines edges;
        Paths paths;
        ClosedPaths polygons;
        ClosedPaths triangles;
    };

}