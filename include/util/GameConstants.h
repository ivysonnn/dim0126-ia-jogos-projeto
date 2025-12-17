#pragma once

// DEFINIÇÕES GERAIS DA JANELA/JOGO
const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 720;
const float TARGET_FPS = 60.0f;


// CONSTANTES DE PERSONAGEM

const float PLAYER_SIZE = 64.0f;
const float PLAYER_SPEED = 250.0f;
const float NPC_SIZE = 32.0f;
const float NPC_SPEED = 200.0f;

const int PLAYER_INITIAL_HEALTH = 100;
const int NPC_INITIAL_HEALTH = 50;

const int NPC_ATTACK_DAMAGE = 10;
const int NPC_ATTACK_FRAME_DAMAGE = 4;
const float PLAYER_KNOCKBACK_STRENGTH = 35.0f;


// CONSTANTES DE ANIMAÇÃO 
const float PLAYER_ANIM_FRAME_TIME = 0.7f;
const float PLAYER_HIT_ANIM_FRAME_TIME = 0.1f;
const float NPC_ANIM_FRAME_TIME = 0.4f;
const float NPC_ATTACK_ANIM_FRAME_TIME = 0.05f;

// Quantidade de frames do sprite do PLAYER
const int PLAYER_IDLE_COUNT = 2;
const int PLAYER_WALK_X_COUNT = 2;
const int PLAYER_WALK_Y_COUNT = 3;
const int PLAYER_HIT_COUNT = 2;

const int NPC_IDLE_COUNT = 6;
const int NPC_PURSUING_COUNT = 4;
const int NPC_DEAD_COUNT = 4;
const int NPC_ATTACK_COUNT = 8;