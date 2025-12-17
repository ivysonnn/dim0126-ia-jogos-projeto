#include "raylib.h"
#include <core/Character.h>
#include <cstdint>
#include <vector>

enum class NPCState {
    IDLE,
    PURSUING,
    ATTACKING,
    DEAD
};

class NPC : public Character {
    public: 
        NPC(float x, float y, Texture2D initialTexture);

        void Draw() override;
        void Update(float deltaTime, const TileMap& map) override;
        void Pursue(Vector2 nextTilePos, float deltaTime);
        void SetPath(std::vector<Vector2>& newPath);
        std::vector<Vector2> GetPath() { return currentPath; }
        bool NeedsNewPath(Vector2 playerTile);
        Rectangle GetFeetCollider() const override;
        Rectangle GetAttackRange() const;
        Vector2 GetFeetCenter() const override;

        NPCState getState() { return state; }
        void setState(NPCState state);

        void TakeDamage(int8_t damage) override;

        bool canDealDamage;

    private:
        std::vector<Vector2> currentPath;
        int pathIndex;
        NPCState state;

        int8_t idle_index;
        float idle_timer;

        int8_t walk_index;
        float walk_timer;

        int8_t attack_index;
        float attack_timer;

        int8_t dead_index;
        float dead_timer;

        void Sprites(float deltaTime) override;
};