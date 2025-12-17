#pragma once

#include <raylib.h>
#include <core/Tile.h>
#include <vector>

class TileMap {
    public:
        TileMap(int width, int height, int tileSize);

        int GetWidth() const { return width; }
        int GetHeight() const { return height; }
        int GetTileSize() const { return tileSize; }

        bool IsInside(int tx, int ty) const;
        bool IsBlocked(int tx, int ty) const;

        void SetBlocked(int tx, int ty, bool isBlocked);

        Vector2 WorldToTile(Vector2 pos) const;
        Vector2 TileToWorld(int tx, int ty) const;

        void SetTile(int x, int y, bool isBlocked);
        Tile& GetTile(int x, int y);
        Vector2 TileCenter(int tx, int ty) const;

        void Draw() const;
    private:
        int width;
        int height;
        int tileSize;

        std::vector<Tile> tiles;
};