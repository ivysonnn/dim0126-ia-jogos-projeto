#pragma once

#include <common/Facing.h>
#include <core/TileMap.h>
#include <cstdint>
#include <raylib.h>

class Character {
	public:
		virtual void Update(float deltaTime, const TileMap& map) = 0;
		virtual void Draw() = 0;
		bool CheckTileCollisions(const TileMap& map);

		int8_t getHealth() { return health; }
		Vector2 getPosition() { return Vector2 {x, y}; }
		Texture2D getTexture() { return texture; }
        virtual void TakeDamage(int8_t damage) = 0;

		Rectangle source;
		Rectangle dest;

		Texture2D texture;

		bool isColliding;
	protected: 
		cmn::Facing facing;
		int8_t health;
		float x, y;
		float speed;
		bool isDead;
		int8_t idle_index;

		float idle_timer;

		virtual Rectangle GetFeetCollider() const = 0;
		virtual Vector2 GetFeetCenter() const = 0;
		virtual void Sprites(float deltaTime) = 0;
};