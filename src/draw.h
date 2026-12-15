#pragma once
#include "game.h"

static Texture2D atlas;
static const Color navy = {8, 24, 45, 255};
static const Color mint = {106, 239, 218, 255};

static void sprite(int id, int x, int y, int size, int flip) {
    int w = id == 18 ? 96 : 64;
    Rectangle src = {(id%5)*100, (id/5)*96, w, flip ? -w : w};
    Rectangle dest = {x - size/2, y - size/2, size, size};
    DrawTexturePro(atlas, src, dest, (Vector2){0}, 0, WHITE);
}

static void center(const char *text, int y, int size, Color color) {
    DrawText(text, (WIDTH - MeasureText(text, size))/2, y, size, color);
}

static void hud(Game *g) {
    DrawRectangle(0,0,WIDTH,34,navy);
    DrawText(TextFormat("VITE %d",g->lives),14,8,18,WHITE);
    for (int i=0;i<3;i++)
        DrawRectangle(111+i*23,11,19,12,i<g->energy ? GOLD : DARKGRAY);
    DrawText(TextFormat("ONDATA %02d",g->wave),205,8,18,mint);
    if (g->power>0) DrawText(TextFormat("POW %ds",(int)ceilf(g->power)),349,8,18,GOLD);
    DrawText(TextFormat("%07d",g->score),526,7,20,WHITE);
    if (g->boss.type && g->warning <= 0) {
        DrawRectangle(186,40,268,16,navy);
        DrawRectangle(190,44,260*g->hp/BOSS_HP,8,ORANGE);
    }
    if (g->warning>0) {
        DrawRectangle(0,181,WIDTH,50,navy);
        center("BOSS IN ARRIVO",194,24,GOLD);
    }
}

static void ocean(Game *g) {
    int scroll = (int)(g->time * 48) % 32;
    for (int y = -16; y < 496; y += 32)
        for (int x = 16; x < WIDTH; x += 32)
            sprite(7, x, y + scroll, 32, 0);
    for (int i = 0; i < 7; i++) {
        Entity e = g->islands[i];
        sprite(7 + e.type, (int)e.x, (int)e.y, 64, 0);
    }
}

static void draw(Game *g) {
    ocean(g);
    if (g->boss.type && g->warning <= 0) {
        int x = (int)g->boss.x, y = (int)g->boss.y;
        sprite(18,x,y,124,1);
        if (g->flash>0) DrawCircle(x,y+23,9,GOLD);
    }
    for (int i=0;i<MAX_DROPS;i++) {
        Entity item = g->drops[i];
        if (!item.type) continue;
        int x = (int)item.x, y = (int)item.y;
        DrawCircle(x,y,19,item.type==1 ? GOLD : mint);
        DrawCircle(x,y,17,navy);
        sprite(18+item.type,x,y,25,0);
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
    hud(g);
}


static void menu(Game *g, int over, int choice) {
    ocean(g);
    DrawRectangle(0,0,640,480,Fade(navy,0.38f));
    DrawRectangle(96,60,448,360,Fade(navy,0.94f));
    DrawRectangle(96,60,448,4,mint);
    DrawRectangle(96,416,448,4,mint);
    center(over ? "FINE MISSIONE" : "ARCADE   /   01",85,16,mint);
    center(over ? "GAME OVER" : "SKY TIDE",113,56,GOLD);
    if (over) {
        center(TextFormat("PUNTI  %07d",g->score),190,24,WHITE);
        center(TextFormat("ONDATA  %02d",g->wave),224,16,mint);
    } else {
        for (int i=-1;i<=1;i++)
            sprite((int)(g->time*10)%2,320+i*70,205+abs(i)*15, i ? 36 : 58,0);
    }
    for (int i=0;i<2;i++) {
        int y=264+i*43;
        if (i==choice) DrawRectangle(195,y,250,36,mint);
        center(i ? "ESCI" : (over ? "RIPROVA" : "GIOCA"),y+8,20,i==choice ? navy : WHITE);
    }
    center("FRECCE   Movimento     SPAZIO   Fuoco",357,15,WHITE);
    center("INVIO   Conferma",383,15,mint);
}
