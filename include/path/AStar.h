#pragma once 

#include "core/TileMap.h"
#include <raylib.h>
#include <vector>

namespace pathfinding {
    namespace astar {
        struct Node {
            int x, y;
            float g;
            float h;
            float f;
            Node* parent;
        };
    }
    class AStar {
        public:
            std::vector<Vector2> FindPath(
                const TileMap& map,
                Vector2 startTile,
                Vector2 goalTile
            );
        private:
            float ManhattanHeuristic(Vector2 a, Vector2 b);
    };
}