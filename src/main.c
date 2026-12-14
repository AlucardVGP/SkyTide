#include "raylib.h"
#include "draw.h"
#include <stdlib.h>
#include <time.h>

static Texture2D textures[18];

void sprite(int id, int x, int y, int size, int flip) {
    Texture2D t = textures[id];
    Rectangle src = {0, 0, t.width, flip ? -t.height : t.height};
    Rectangle dest = {x - size/2, y - size/2, size, size};
    DrawTexturePro(t, src, dest, (Vector2){0}, 0, WHITE);
}

void hud(int lives, int energy, int score) {
    DrawRectangle(0, 0, WIDTH, 32, (Color){9, 28, 54, 255});
    DrawText(TextFormat("VITE   %d", lives), 16, 7, 18, WHITE);
    DrawText("ENERGIA", 170, 7, 18, WHITE);
    for (int i = 0; i < 3; i++)
        DrawRectangle(270 + 32*i, 9, 28, 14, i < energy ? GOLD : DARKGRAY);
    DrawText(TextFormat("PUNTI  %06d", score), 460, 7, 18, WHITE);
}

int main(void) {
    Game g = {0};
    srand((unsigned)time(NULL));
    InitWindow(WIDTH, HEIGHT, "Sky Tide");
    ChangeDirectory(GetApplicationDirectory());
    InitAudioDevice();
    for (int i = 0; i < 18; i++) {
        Image im = LoadImage(TextFormat("assets/%s.bmp", names[i]));
        ImageFormat(&im, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        ImageColorReplace(&im, (Color){255,0,255,255}, BLANK);
        textures[i] = LoadTextureFromImage(im);
        UnloadImage(im);
    }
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
    while (!WindowShouldClose()) {
        UpdateMusicStream(music);
        if (!g.lives && IsKeyPressed(KEY_R)) start(&g);
        int x = IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT);
        int y = IsKeyDown(KEY_DOWN) - IsKeyDown(KEY_UP);
        float dt = GetFrameTime();
        update(&g, x, y, IsKeyDown(KEY_SPACE), dt > 0.03f ? 0.03f : dt);
        if (g.fired) PlaySound(shot);
        if (g.boom & 1) PlaySound(blast);
        if (g.boom & 2) PlaySound(loss);
        BeginDrawing();
        ClearBackground(BLUE);
        draw(&g);
        EndDrawing();
    }
    finish(&g);
    UnloadMusicStream(music);
    UnloadSound(shot);
    UnloadSound(blast);
    UnloadSound(loss);
    for (int i = 0; i < 18; i++) UnloadTexture(textures[i]);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}

