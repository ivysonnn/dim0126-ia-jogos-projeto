#include "core/Player.h"
#include <memory>
#include <raylib.h>
#include <map>
#include <string>

#include <core/NPC.h>
#include <core/TileMap.h>
#include <path/AStar.h>

enum class GameState {
    START,
    PLAYING,
    WON,
    LOST
};

class Game {
    public:
        Game();
        ~Game();
        void Run();
    private:
        std::map<std::string, Texture2D> textures;
        std::unique_ptr<NPC> npc;
        std::unique_ptr<Player> player;
        std::unique_ptr<TileMap> map;
        std::unique_ptr<pathfinding::AStar> astar;

        GameState currentGameState;

        bool debugMode;

        void InitEntities();
        void GenerateMap();

        void LoadAssets();
        void UnloadAssets();
        Texture2D GetTexture(const char* texName);

        void UpdateTextures();
        void Update();
        void UpdateStart();
        void UpdatePlaying(float deltaTime);
        void UpdateWon();
        void UpdateLost();

        void ChangeBlock(Vector2 mousPos);

        void Draw();
        void DrawStart();
        void DrawPlaying();
        void DrawWon();
        void DrawLost();
        void DrawInfo();

        void RestartGame();
};

