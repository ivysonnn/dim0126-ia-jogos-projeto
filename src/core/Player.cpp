#include "common/Facing.h"
#include <raylib.h>
#include <raymath.h>
#include <core/Player.h>

#include <util/GameConstants.h>

Player::Player(float x, float y, Texture2D initialTexture) {
    this->x =x;
    this->y = y;

    this->speed = PLAYER_SPEED;
    this->health = PLAYER_INITIAL_HEALTH;

    this->state = PlayerState::IDLE;

    this->idle_timer = PLAYER_ANIM_FRAME_TIME;
    this->walk_timer = 0.1f;
    this->hit_timer = PLAYER_HIT_ANIM_FRAME_TIME;
    
    this->source = Rectangle{0, 0, PLAYER_SIZE, PLAYER_SIZE};
    this->dest = Rectangle{x, y, PLAYER_SIZE * 1.5f, PLAYER_SIZE * 1.5f };

    this->texture = initialTexture;

    this->isColliding = false;
}

void Player::Update(float deltaTime, const TileMap& map) {
    if (state == PlayerState::HITTING) {
        Sprites(deltaTime);
        return;
    }

    Vector2 movement = {0.0f, 0.0f};
    float oldX = x;
    float oldY = y;

    if(IsKeyDown(KEY_W)) movement.y -= 1.0f;
    if(IsKeyDown(KEY_S)) movement.y += 1.0f;
    if(IsKeyDown(KEY_D)) movement.x += 1.0f;
    if(IsKeyDown(KEY_A)) movement.x -= 1.0f;

    movement = Vector2Normalize(movement);

    this->x += movement.x * speed * deltaTime;
    if (CheckTileCollisions(map)) {
        this->x = oldX;
    }
    this->y += movement.y * speed * deltaTime;
    if (CheckTileCollisions(map)) {
        this->y = oldY;
    }

    this->dest.x = x;
    this->dest.y = y;

    this->state = (Vector2Length(movement) > 0.0f) ? PlayerState::WALKING : PlayerState::IDLE;

    if (movement.x > 0) facing = cmn::Facing::RIGHT;
    if (movement.x < 0) facing = cmn::Facing::LEFT;

    Sprites(deltaTime);
}

void Player::TakeDamage(int8_t damage) {
    if (health > 0) {
        health -= damage;
        state = PlayerState::HITTING;
        hit_index = 0;
        hit_timer = PLAYER_HIT_ANIM_FRAME_TIME;
    }
}

void Player::ApplyKnockback(Vector2 force, const TileMap& map) {
    float oldX = x;
    x += force.x;
    if (CheckTileCollisions(map)) {
        x = oldX;
    }

    float oldY = y;
    y += force.y;
    if (CheckTileCollisions(map)) {
        y = oldY;
    }
}

void Player::Draw() {
    Rectangle drawSource = source;

    if (facing == cmn::Facing::LEFT) {
        drawSource.width = -source.width;
        drawSource.x += source.width;
    } 

    float shadowWidth = 16.0f;
    float shadowHeight = 6.0f;

    Vector2 shadowPos = {
        x + PLAYER_SIZE / 20,
        y + PLAYER_SIZE - 22
    };

    DrawEllipse(
        shadowPos.x,
        shadowPos.y,
        shadowWidth,
        shadowHeight,
        Fade(BLACK, 0.35f)
    );

    DrawTexturePro(this->getTexture(), drawSource, dest, (Vector2){dest.width/2, dest.height/2}, 0, WHITE);
}

void Player::Sprites(float deltaTime) {
    if (this->state == PlayerState::IDLE) {
        walk_x_index = 0;
        idle_timer -= deltaTime;
        if (idle_timer < 0) {
            idle_timer = PLAYER_ANIM_FRAME_TIME;
            idle_index++;
            if (idle_index > PLAYER_IDLE_COUNT) idle_index = 0;
            source.y = PLAYER_SIZE * idle_index;
        }
    }

    if (this->state == PlayerState::WALKING) {
        idle_index = 0;
        walk_timer -= deltaTime;
        if (walk_timer < 0) {
            walk_timer = 0.1;
            walk_x_index++;
            if (walk_x_index > 2) {
                walk_x_index = 1;
                walk_y_index += 1;

                if (walk_y_index > 3) walk_y_index = 0;
            }

            source.x = PLAYER_SIZE * walk_x_index;
            source.y = PLAYER_SIZE * walk_y_index;
        }
    }

    if (this->state == PlayerState::HITTING) {
        hit_timer -= deltaTime;
        if (hit_timer < 0) {
            hit_timer = PLAYER_HIT_ANIM_FRAME_TIME;
            hit_index++;
            if (hit_index >= PLAYER_HIT_COUNT) {
                hit_index = 0;
                state = PlayerState::IDLE;
            }
        }
        source.x = PLAYER_SIZE * hit_index;
    }
}

Rectangle Player::GetFeetCollider() const {
    return {
        x - 12,
        y + 36,
        30, 
        12
    };
}

Vector2 Player::GetFeetCenter() const {
    Rectangle feet = GetFeetCollider();
    return {
        feet.x + feet.width / 2,
        feet.y + feet.height / 2
    };
}

Rectangle Player::GetNoiseBox() const {
    return {
        x - 300,
        y - 300,
        600,
        600 
    };
}