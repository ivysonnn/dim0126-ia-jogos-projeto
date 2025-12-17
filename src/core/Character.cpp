#include "core/TileMap.h"
#include "raylib.h"
#include <cmath>
#include <core/Character.h>

void Character::Update(float, const TileMap&) {}
void Character::Draw() {}

bool Character::CheckTileCollisions(const TileMap& map) {
    Rectangle feet = GetFeetCollider();

    int left   = (int)floorf(feet.x / map.GetTileSize());
    int right  = (int)floorf((feet.x + feet.width) / map.GetTileSize());
    int top    = (int)floorf(feet.y / map.GetTileSize());
    int bottom = (int)floorf((feet.y + feet.height) / map.GetTileSize());

    
    for (int ty = top; ty <= bottom; ++ty) {
        for (int tx = left; tx <= right; ++tx) {
            if (map.IsBlocked(tx, ty)) {
                isColliding = true;
                return true;
            }
        }
    }

    isColliding = false;
    return false;
}