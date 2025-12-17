#include "common/Facing.h"
#include "core/TileMap.h"
#include "raylib.h"
#include "raymath.h"
#include "util/GameConstants.h"
#include <core/NPC.h>

NPC::NPC(float x, float y, Texture2D initialTexture) {
    this->x =x;
    this->y = y;

    this->state = NPCState::IDLE;
    this->pathIndex = 0;
    this->canDealDamage = false;

    this->speed = NPC_SPEED;
    this->health = NPC_INITIAL_HEALTH;

    idle_index = 0;
    idle_timer = NPC_ANIM_FRAME_TIME;

    walk_index = 0;
    walk_timer = NPC_ANIM_FRAME_TIME;

    attack_index = 0;
    attack_timer = NPC_ATTACK_ANIM_FRAME_TIME;

    dead_index = 0;
    dead_timer = NPC_ANIM_FRAME_TIME;

    
    this->source = Rectangle{0, 0, NPC_SIZE, NPC_SIZE};
    this->dest = Rectangle{x, y, NPC_SIZE * 3, NPC_SIZE * 3};
    this->texture = initialTexture;
}

void NPC::Update(float deltaTime, const TileMap& map) {
    if (currentPath.empty()) {
        state = NPCState::IDLE;
    }
    Sprites(deltaTime);

    if (state == NPCState::PURSUING) {
        if (pathIndex >= currentPath.size()) return;

        Vector2 targetTile = currentPath[pathIndex];
        Vector2 targetWorld = map.TileCenter((int)targetTile.x, (int)targetTile.y);

        Pursue(targetWorld, deltaTime);

        if (Vector2Distance(GetFeetCenter(), targetWorld) <
        map.GetTileSize() * 0.25f) {
            pathIndex++;
        }
    }
}

void NPC::Pursue(Vector2 targetWorld, float deltaTime) {
    Vector2 currentPos = GetFeetCenter();

    Vector2 dir = Vector2Subtract(targetWorld, currentPos);
    float dist = Vector2Length(dir);

    if (dist < 1.0f) return;

    dir = Vector2Scale(dir, 1.0f / dist);

    if (dir.x > 0) facing = cmn::Facing::RIGHT;
    if (dir.x < 0) facing = cmn::Facing::LEFT;

    x += dir.x * speed * deltaTime;
    y += dir.y * speed * deltaTime;
}

void NPC::SetPath(std::vector<Vector2>& newPath) {
    currentPath = newPath;
    if (!newPath.empty()) 
        pathIndex = 1;
}

bool NPC::NeedsNewPath(Vector2 playerTile) {
    if (currentPath.empty()) return true;
    return playerTile != currentPath.back();
}


void NPC::Draw() {
    float shadowWidth = 16.0f;
    float shadowHeight = 6.0f;

    Vector2 shadowPos = {
        x + NPC_SIZE / 12,
        y + NPC_SIZE + 15
    };

    Rectangle drawSource = source;
    if (facing == cmn::Facing::LEFT) {
        drawSource.width = -source.width;
        drawSource.x += source.width;
    } 

    DrawEllipse(
        shadowPos.x,
        shadowPos.y,
        shadowWidth,
        shadowHeight,
        Fade(BLACK, 0.35f)
    );

    // Update dest rectangle position before drawing
    this->dest.x = this->x;
    this->dest.y = this->y;

    DrawTexturePro(this->getTexture(), drawSource, dest, (Vector2){dest.width/2, dest.height/2}, 0, WHITE);
}

void NPC::Sprites(float deltaTime) {
    canDealDamage = false;

    if (this->state == NPCState::IDLE) {
        walk_index = 0;
        idle_timer -= deltaTime;
        if (idle_timer < 0) {
            idle_timer = NPC_ANIM_FRAME_TIME;
            idle_index++;
            if (idle_index >= NPC_IDLE_COUNT) idle_index = 0;
            source.x = NPC_SIZE * idle_index;
        }
    }

    if (this->state == NPCState::PURSUING) {
        idle_index = 0;
        walk_timer -= deltaTime;
        if ( walk_timer < 0) {
            walk_timer = NPC_ANIM_FRAME_TIME;
            walk_index++;
            if ( walk_index >= NPC_PURSUING_COUNT) walk_index = 0;
            source.x = NPC_SIZE * walk_index;
        }
    }

    if (this->state == NPCState::ATTACKING) {
        walk_index = 0;
        idle_index = 0;
        attack_timer -= deltaTime;
        if (attack_timer < 0) {
            attack_timer = NPC_ATTACK_ANIM_FRAME_TIME;
            attack_index++;
            if (attack_index >= NPC_ATTACK_COUNT) {
                attack_index = 0;
                setState(NPCState::PURSUING);
            }

            if(attack_index == NPC_ATTACK_FRAME_DAMAGE) {
                canDealDamage = true;
            }
        }
        source.x = NPC_SIZE * attack_index;
    }

    if (this->state == NPCState::DEAD) {
        walk_index = 0;
        idle_index = 0;
        attack_index = 0;
        dead_timer -= deltaTime;
        if (dead_timer < 0) {
            dead_timer = NPC_ANIM_FRAME_TIME;
            if (dead_index < NPC_DEAD_COUNT -1)
                dead_index++;
        }
        source.x = NPC_SIZE * dead_index;
    }
}

void NPC::TakeDamage(int8_t damage) {
    if (health > 0) {
        health -= damage;
        if (health <= 0) {
            setState(NPCState::DEAD);
        }
    }
}

void NPC::setState(NPCState state) {
    if (this->state == NPCState::DEAD) return;
    this->state = state;
}

Rectangle NPC::GetFeetCollider() const {
    return {
        x - 14,
        y + 40,
        30, 
        14
    };
}

Rectangle NPC::GetAttackRange() const {
    return {
        x - 50,
        y - 25,
        100,
        100
    };
}

Vector2 NPC::GetFeetCenter() const {
    Rectangle feet = GetFeetCollider();
    return {
        feet.x + feet.width / 2,
        feet.y + feet.height / 2
    };
}