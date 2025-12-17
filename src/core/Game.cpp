#include "core/TileMap.h"
#include "path/AStar.h"
#include "raylib.h"
#include <core/Game.h>
#include <core/Player.h>

#include <memory>
#include <util/GameConstants.h>
#include <vector>
#include "raymath.h"

Game::Game() {
    astar = std::make_unique<pathfinding::AStar>();
    debugMode = false;
    currentGameState = GameState::START;
}

Game::~Game() {
    UnloadAssets();
}

void Game::Run() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "GAME");
    SetTargetFPS(90);

    LoadAssets();

    InitEntities();
    GenerateMap();

    while(!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            Update();
            Draw();
        EndDrawing();
    }
}

void Game::LoadAssets() {
    textures["player_idle"] = LoadTexture("../assets/sprites/player/Idle.png");
    textures["player_walk"] = LoadTexture("../assets/sprites/player/Walk.png");
    textures["player_hit"] = LoadTexture("../assets/sprites/player/Hit.png");
    textures["npc_idle"] = LoadTexture("../assets/sprites/npc/Idle.png");
    textures["npc_pursuing"] = LoadTexture("../assets/sprites/npc/Pursue.png");
    textures["npc_attack"] = LoadTexture("../assets/sprites/npc/Attack.png");
    textures["npc_dead"] = LoadTexture("../assets/sprites/npc/Dead.png");
}

void Game::UnloadAssets() {
    for (auto const& [key, tex] : textures) {
        UnloadTexture(tex);
    }

    textures.clear();
}

Texture2D Game::GetTexture(const char* texName) {
    if (textures.count(texName)) {
        return textures[texName];
    }

    return Texture2D{};
}

void Game::Update() {
    switch (currentGameState) {
        case GameState::START:
            UpdateStart();
            break;
        case GameState::PLAYING:
            UpdatePlaying(GetFrameTime());
            break;
        case GameState::WON:
            UpdateWon();
            break;
        case GameState::LOST:
            UpdateLost();
            break;
    }
}

void Game::UpdateStart() {
    if (GetKeyPressed() != 0) {
        currentGameState = GameState::PLAYING;
    }
}

void Game::UpdatePlaying(float deltaTime) {
    UpdateTextures();
    player->Update(deltaTime, *map);
    npc->Update(deltaTime, *map);

    if (player->getHealth() <= 0) {
        currentGameState = GameState::LOST;
    }
    if (npc->getHealth() <= 0) {
        currentGameState = GameState::WON;
    }

    Vector2 npcTilePos = map->WorldToTile(npc->GetFeetCenter());
    Vector2 playerTilePos = map->WorldToTile(player->GetFeetCenter());

    if (CheckCollisionRecs(player->GetFeetCollider(), npc->GetAttackRange())) {
        if (npc->getState() != NPCState::DEAD && npc->getState() != NPCState::ATTACKING) {
            npc->setState(NPCState::ATTACKING);
        }
    }

    if (player->getState() == PlayerState::WALKING && !debugMode) {
        if (CheckCollisionRecs(player->GetNoiseBox(), npc->GetFeetCollider())) {
            npc->setState(NPCState::PURSUING);
        }
    }

    if (npc->canDealDamage) {
        player->TakeDamage(NPC_ATTACK_DAMAGE);
        Vector2 knockbackDir = Vector2Normalize(Vector2Subtract(player->getPosition(), npc->getPosition()));
        player->ApplyKnockback(Vector2Scale(knockbackDir, PLAYER_KNOCKBACK_STRENGTH), *map);
    }

    if (npc->NeedsNewPath(playerTilePos)) {
        std::vector<Vector2> newPath = astar->FindPath(*map, npcTilePos, playerTilePos);
        npc->SetPath(newPath);
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mousPos = GetMousePosition();
        ChangeBlock(mousPos); 
    }

    if (IsKeyPressed(KEY_V)) {
        debugMode = !debugMode;
        if (npc->getState() != NPCState::IDLE) npc->setState(NPCState::IDLE);
    }
}

void Game::UpdateWon() {
    npc->setState(NPCState::DEAD);
}

void Game::UpdateLost() {
    npc->setState(NPCState::IDLE);
    if (IsKeyPressed(KEY_R)) {
        RestartGame();
    }
}

void Game::Draw() {
    switch (currentGameState) {
        case GameState::START:
            DrawStart();
            break;
        case GameState::PLAYING:
            DrawPlaying();
            break;
        case GameState::WON:
            DrawWon();
            break;
        case GameState::LOST:
            DrawLost();
            break;
    }
}

void Game::DrawStart() {
    DrawText("Press any key to start", SCREEN_WIDTH / 2 - MeasureText("Press any key to start", 40) / 2, SCREEN_HEIGHT / 2 - 40, 40, BLACK);
}

void Game::DrawPlaying() {
    map->Draw();
    Vector2 mousPos = GetMousePosition();
    Vector2 tilePos = map->WorldToTile(mousPos);
    int tx = (int)tilePos.x;
    int ty = (int)tilePos.y;

    if (debugMode) {
        for (auto& tile : npc->GetPath()) {
            DrawRectangle(
                tile.x * map->GetTileSize(),
                tile.y * map->GetTileSize(),
                map->GetTileSize(),
                map->GetTileSize(),
                Fade(BLUE, 0.5f)
            );
        }
        DrawRectangleLinesEx(npc->GetAttackRange(), 1, RED);
        if (player->getState() == PlayerState::WALKING) {
            DrawRectangleLinesEx(player->GetNoiseBox(), 1, RED);
        }
        if(player->isColliding) DrawRectangleRec(player->GetFeetCollider(), Fade(RED, 0.5f));
    }

    if (tx >= 0 && ty >= 0 &&
        tx < map->GetWidth() &&
        ty < map->GetHeight()) {

        DrawRectangleLines(
            tx * map->GetTileSize(),
            ty * map->GetTileSize(),
            map->GetTileSize(),
            map->GetTileSize(),
            BLACK
        );
    }
    if (player->getPosition().y > npc->getPosition().y) {
        npc->Draw();
        player->Draw();
    } else {
        player->Draw();
        npc->Draw();
    }
    DrawInfo();
}

void Game::DrawWon() {
    DrawPlaying();
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(RAYWHITE, 0.8f));
    DrawText("YOU WIN", SCREEN_WIDTH / 2 - MeasureText("YOU WIN", 40) / 2, SCREEN_HEIGHT / 2 - 40, 40, BLACK);
}

void Game::DrawLost() {
    map->Draw();
    npc->Draw();
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.8f));
    DrawText("Game Over", SCREEN_WIDTH / 2 - MeasureText("Game Over", 40) / 2, SCREEN_HEIGHT / 2 - 40, 40, RED);
    DrawText("Press R to restart", SCREEN_WIDTH / 2 - MeasureText("Press R to restart", 20) / 2, SCREEN_HEIGHT / 2 + 20, 20, RAYWHITE);
}

void Game::RestartGame() {
    InitEntities();
    currentGameState = GameState::PLAYING;
}

void Game::InitEntities() {
    player = std::make_unique<Player>(SCREEN_WIDTH/2, 70, GetTexture("player_idle"));
    npc = std::make_unique<NPC>(SCREEN_WIDTH/2, SCREEN_HEIGHT/2, GetTexture("npc_idle"));
}

void Game::GenerateMap() {
    const int tileSize = 32;

    const int tilesX = (SCREEN_WIDTH  + tileSize - 1) / tileSize;
    const int tilesY = (SCREEN_HEIGHT + tileSize - 1) / tileSize;

    map = std::make_unique<TileMap>(tilesX, tilesY, tileSize);

    // bordas (paredes)
    for (int x = 0; x < tilesX; x++) {
        map->SetTile(x, 0, true);
        map->SetTile(x, tilesY - 1, true);
    }

    for (int y = 0; y < tilesY; y++) {
        map->SetTile(0, y, true);
        map->SetTile(tilesX - 1, y, true);
    }

    // chão interno
    for (int y = 1; y < tilesY - 1; y++) {
        for (int x = 1; x < tilesX - 1; x++) {
            map->SetTile(x, y, false);
        }
    }

    // alguns obstáculos internos (exemplo)
    for (int x = 10; x < 20; x++) {
        map->SetTile(x, 10, true);
    }
}
void Game::ChangeBlock(Vector2 mousePos) {
    Vector2 tilePos = map->WorldToTile(mousePos);

    int tx = (int)tilePos.x;
    int ty = (int)tilePos.y;

    Tile& tile = map->GetTile(tx, ty);
    tile.isBlocked = !tile.isBlocked;
}

void Game::UpdateTextures() {
    switch (player->getState()) {
        case PlayerState::IDLE:
            player->texture = GetTexture("player_idle");
            break;
        case PlayerState::WALKING:
            player->texture = GetTexture("player_walk");
            break;
        case PlayerState::HITTING:
            player->texture = GetTexture("player_hit");
            break;
    }

    switch(npc->getState()) {
        case NPCState::IDLE: npc->texture = GetTexture("npc_idle"); break;
        case NPCState::PURSUING: npc->texture = GetTexture("npc_pursuing"); break;
        case NPCState::ATTACKING: npc->texture = GetTexture("npc_attack"); break;
        case NPCState::DEAD: npc->texture = GetTexture("npc_dead"); break;
        default: break;
    }

}

void Game::DrawInfo() {
    int y = 10;
    const int lineHeight = 20;

    // ---- DEBUG MODE ----
    DrawText(
        TextFormat("DEBUG: %s", debugMode ? "ON" : "OFF"),
        10, y, 18,
        debugMode ? GREEN : RED
    );
    y += lineHeight;

    // ---- SCREEN SIZE ----
    DrawText(
        TextFormat("SCREEN: %d x %d",
            GetScreenWidth(),
            GetScreenHeight()
        ),
        10, y, 18, 
        WHITE
    );
    y += lineHeight;

    // ---- PLAYER HEALTH ----
    DrawText(
        TextFormat("PLAYER HEALTH: %d", player->getHealth()),
        10, y, 18, GREEN
    );
    y += lineHeight;

    // ---- NPC STATE ----
    const char* npcStateStr = "UNKNOWN";

    switch (npc->getState()) {
        case NPCState::IDLE:     npcStateStr = "IDLE"; break;
        case NPCState::PURSUING:   npcStateStr = "PURSUING"; break;
        case NPCState::ATTACKING: npcStateStr = "ATTACKING"; break;
        case NPCState::DEAD: npcStateStr = "DEAD"; break;
        default: break;
    }

    DrawText(
        TextFormat("ENEMY STATE: %s", npcStateStr),
        10, y, 18, BLUE
    );
}