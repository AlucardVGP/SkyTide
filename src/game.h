#pragma once

enum { WIDTH = 640, HEIGHT = 480, MAX_FOES = 24, MAX_SHOTS = 96, MAX_FX = 32, MAX_DROPS = 6, BOSS_HP = 24 };

typedef struct {
    float x, y, vx, vy, timer;
    int type;
} Entity;

typedef struct {
    Entity player, foes[MAX_FOES], shots[MAX_SHOTS], explosions[MAX_FX], islands[7];
    int lives, energy, score, fired, boom;
    struct xvector_t *activeFoes;
    Entity boss, drops[MAX_DROPS];
    int locked, hp, wave, kills, picked;
    float power, flash, warning;
    float spawn, time, cooldown;
} Game;

void finish(Game *g);
void start(Game *g);
void update(Game *g, int dx, int dy, int fire, float dt);
