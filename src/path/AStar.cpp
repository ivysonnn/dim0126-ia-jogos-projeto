#include "core/TileMap.h"
#include "raylib.h"
#include <algorithm>
#include <path/AStar.h>
#include <cmath>
#include <vector>

float pathfinding::AStar::ManhattanHeuristic(Vector2 a, Vector2 b) {
    return fabsf(a.x - b.x) + fabsf(a.y - b.y);
}

std::vector<Vector2> pathfinding::AStar::FindPath(const TileMap& map, Vector2 startTile, Vector2 goalTile) {
    std::vector<pathfinding::astar::Node*> open;
    std::vector<pathfinding::astar::Node*> closed;
    
    astar::Node* startNode = new astar::Node{
        (int)startTile.x, (int)startTile.y,
        0.0f,
        ManhattanHeuristic(startTile, goalTile),
        0.0f,
        nullptr
    };
    startNode->f = startNode->h;

    open.push_back(startNode);

    while (!open.empty()) {
        auto currentIt = std::min_element(open.begin(), open.end(), 
        [](astar::Node* a, astar::Node* b) {
            return a->f < b->f;
        });

        astar::Node* current = *currentIt;
        if (current->x == (int)goalTile.x && current->y == (int)goalTile.y) {
            std::vector<Vector2> path;
            while (current) {
                path.push_back({ (float)current->x, (float)current->y});
                current = current->parent;
            }
            std::reverse(path.begin(), path.end());

            for (astar::Node* n : open) delete n;
            for (astar::Node* n : closed) delete n;

            return path;
        }

        open.erase(currentIt);
        closed.push_back(current);

        const int dirs[4][2] = {
            {1, 0}, {-1, 0}, {0, 1}, {0, -1}
        };

        for (auto& d : dirs) {
            int nx = current->x + d[0];
            int ny = current->y + d[1];

            if (map.IsBlocked(nx, ny)) continue;

            bool inClosed = false;
            for (astar::Node* n : closed) {
                if (n->x == nx && n->y == ny) {
                    inClosed = true;
                    break;
                }
            }

            if (inClosed) continue;

            float g = current->g + 1.0f;

            astar::Node* neighbor = nullptr;
            for (astar::Node* n: open) {
                if (n->x == nx && n->y ==ny) {
                    neighbor = n;
                    break;
                }
            }

            if (!neighbor) {
                neighbor = new astar::Node{
                    nx, ny,
                    g,
                    ManhattanHeuristic({(float)nx, (float)ny}, goalTile),
                    0.0f,
                    current
                };
                neighbor->f = neighbor->g + neighbor->h;
                open.push_back(neighbor);
            } else if (g < neighbor->g) {
                neighbor->g = g;
                neighbor->f = neighbor->g + neighbor->h;
                neighbor->parent = current;
            }
        }
    }

    for (astar::Node* n : open) delete n;
    for (astar::Node* n : closed) delete n;

    return {};
}