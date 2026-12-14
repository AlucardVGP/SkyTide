#pragma once
#include "game.h"

static const char *names[] = {
    "player","plane","red","green","blue","shot","ball","sea",
    "reef","rock","sand","blast0","blast1","blast2","blast3","blast4","blast5","blast6"
};

void sprite(int id, int x, int y, int size, int flip);
void hud(int lives, int energy, int score);

static void draw(Game *g) {
    int scroll = (int)(g->time * 48) % 32;
    for (int y = -16; y < 496; y += 32)
        for (int x = 16; x < WIDTH; x += 32)
            sprite(7, x, y + scroll, 32, 0);
    for (int i = 0; i < 7; i++) {
        Entity e = g->islands[i];
        sprite(7 + e.type, (int)e.x, (int)e.y, 64, 0);
    }
    for (int i = 0; i < MAX_FOES; i++) {
        Entity e = g->foes[i];
        if (e.type) sprite(1 + e.type, (int)e.x, (int)e.y, 32, 0);
    }
    for (int i = 0; i < MAX_SHOTS; i++) {
        Entity s = g->shots[i];
        if (s.type) sprite(4 + s.type, (int)s.x, (int)s.y, s.type == 1 ? 14 : 9, 0);
    }
    if (g->lives && (g->player.timer <= 0 || (int)(g->time * 12) % 2))
        sprite((int)(g->time * 10) % 2, (int)g->player.x, (int)g->player.y, 32, 0);
    for (int i = 0; i < MAX_FX; i++) {
        Entity e = g->explosions[i];
        if (e.type) sprite(11 + (int)(e.timer * 16), (int)e.x, (int)e.y, e.type * 40, 0);
    }
    hud(g->lives, g->energy, g->score);
}

