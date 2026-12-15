#include <math.h>
#include <stdlib.h>
#include "raylib.h"
#include "draw.h"
#include <time.h>

int main(void) {
    Game g = {0};
    srand((unsigned)time(NULL));
    InitWindow(WIDTH, HEIGHT, "Sky Tide");
    ChangeDirectory(GetApplicationDirectory());
    InitAudioDevice();
    Image icon = LoadImage("assets/icon.png");
    SetWindowIcon(icon);
    UnloadImage(icon);
    atlas = LoadTexture("assets/atlas.png");
    Music music = LoadMusicStream("assets/music.mp3");
    Sound shot = LoadSound("assets/shot.ogg");
    Sound blast = LoadSound("assets/blast.ogg");
    Sound loss = LoadSound("assets/loss.ogg");
    SetSoundPitch(loss, 0.65f);
    SetSoundVolume(shot, 0.28f);
    SetMusicVolume(music, 0.35f);
    PlayMusicStream(music);
    SetTargetFPS(60);
    start(&g);
    enum { TITLE, PLAY, OVER } screen = TITLE;
    int choice = 0;
    while (!WindowShouldClose()) {
        UpdateMusicStream(music);
        float dt = fminf(GetFrameTime(), 0.03f);
        if (screen != PLAY) {
            g.time += dt;
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN)) choice = 1-choice;
            int retry = screen == OVER && IsKeyPressed(KEY_R);
            if (retry || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                if (choice && !retry) break;
                start(&g);
                screen = PLAY;
                choice = 0;
            }
        } else {
            int x = IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT);
            int y = IsKeyDown(KEY_DOWN) - IsKeyDown(KEY_UP);
            update(&g, x, y, IsKeyDown(KEY_SPACE), dt);
            if (g.fired) PlaySound(shot);
            if (g.boom & 1) PlaySound(blast);
            if (g.boom & 2) PlaySound(loss);
            if (!g.lives) screen = OVER;
        }
        BeginDrawing();
        ClearBackground(BLUE);
        if (screen == PLAY) draw(&g);
        else menu(&g,screen == OVER,choice);
        EndDrawing();
    }
    finish(&g);
    UnloadMusicStream(music);
    UnloadSound(shot);
    UnloadSound(blast);
    UnloadSound(loss);
    UnloadTexture(atlas);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}

