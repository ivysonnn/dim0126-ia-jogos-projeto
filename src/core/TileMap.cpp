#include "raylib.h"
#include <core/TileMap.h>

TileMap::TileMap(int width, int height, int tileSize) : width(width), height(height), tileSize(tileSize) {
    tiles.resize(width * height, Tile{false});
}

bool TileMap::IsInside(int tx, int ty) const {
    return (tx >= 0 && ty >= 0 && tx < width && ty < height);
}

bool TileMap::IsBlocked(int tx, int ty) const {
    if (!IsInside(tx, ty)) return true;

    return tiles[ty * width + tx].isBlocked;
}

void TileMap::SetTile(int x, int y, bool isBlocked) {
    tiles[y * width + x] = Tile{isBlocked};
}

Tile& TileMap::GetTile(int x, int y) {
    return tiles[y * width + x];
}

Vector2 TileMap::TileCenter(int tx, int ty) const {
    return {
        (float)tx * tileSize + (float)tileSize / 2,
        (float)ty * tileSize + (float)tileSize / 2
    };
}

Vector2 TileMap::TileToWorld(int tx, int ty) const {
    return {
        tx * tileSize + tileSize / 2.0f,
        ty * tileSize + tileSize / 2.0f,
    };
}

Vector2 TileMap::WorldToTile(Vector2 pos) const {
    return {
        (float)(pos.x / tileSize),
        (float)(pos.y / tileSize),
    };
}

void TileMap::Draw() const {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Color color = (tiles[y * width + x].isBlocked) ? DARKGRAY : LIGHTGRAY;
                
            DrawRectangle(   
                x * tileSize,
                y * tileSize,
                tileSize,
                tileSize,
                color
            );

            DrawRectangleLines(
                x * tileSize,
                y * tileSize,
                tileSize,
                tileSize,
                Fade(BLACK, 0.2f)
            );
        }
    }
}