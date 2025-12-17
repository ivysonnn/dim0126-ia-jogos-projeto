#pragma once

#include <cstdint>

#include <common/Facing.h>

#include "Character.h"
#include "raylib.h"

enum class PlayerState {
    IDLE,
    WALKING,
    HITTING
};

class Player : public Character {
    public:
        Player(float x, float y, Texture2D initialTexture);
        void Update(float deltaTime, const TileMap& map) override;
        void Draw() override;
        Rectangle GetFeetCollider() const override;
        Vector2 GetFeetCenter() const override;
        void TakeDamage(int8_t damage) override;
        Rectangle GetNoiseBox() const;
        void ApplyKnockback(Vector2 force, const TileMap& map);

        PlayerState getState() { return state; }

    private:
        PlayerState state;
        
        //index dos sprites
        int8_t walk_x_index;
        int8_t walk_y_index;
        int8_t hit_index;

        // sprite timer
        float idle_timer;
        float walk_timer;
        float hit_timer;

        void Sprites(float deltaTime) override;
};