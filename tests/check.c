#include "game.h"

#define CLOVE_SUITE_NAME Flight
#include "clove-unit.h"
#define CHECK(a,b) CLOVE_INT_EQ(a,b)
#define TEST(n) CLOVE_TEST(n)


TEST(Score) {
    Game g = {0};
    start(&g);
    g.foes[0] = (Entity){120,120,0,0,1,1};
    g.shots[0] = (Entity){120,120,0,0,0,1};
    update(&g,0,0,0,0.01f);
    CHECK(100,g.score);
    CHECK(0,g.foes[0].type);
    finish(&g);
}

TEST(Interception) {
    Game g = {0};
    start(&g);
    g.shots[0] = (Entity){120,120,0,0,0,1};
    g.shots[1] = (Entity){120,120,0,0,0,2};
    update(&g,0,0,0,0.01f);
    CHECK(0,g.shots[0].type + g.shots[1].type);
    finish(&g);
}

TEST(Recovery) {
    Game g = {0};
    start(&g);
    g.spawn = 10;
    g.energy = 1;
    g.shots[0] = (Entity){320,420,0,0,0,2};
    update(&g,0,0,0,0.01f);
    CHECK(2,g.lives);
    for (int i = 0; i < 299; i++) update(&g,1,0,1,0.01f);
    CHECK(320,(int)g.player.x);
    CHECK(0,g.fired);
    update(&g,1,0,1,0.02f);
    CHECK(1,g.fired);
    finish(&g);
}

TEST(Contact) {
    Game g = {0};
    start(&g);
    g.foes[0] = g.player;
    update(&g,0,0,0,0.01f);
    CHECK(2,g.energy);
    CHECK(0,g.foes[0].type);
    finish(&g);
}



TEST(Bounds) {
    Game g = {0};
    start(&g);
    g.spawn = 20;
    for (int i = 0; i < 250; i++) update(&g,-1,-1,0,0.02f);
    CHECK(16,(int)g.player.x);
    CHECK(48,(int)g.player.y);
    finish(&g);
}

TEST(FullPool) {
    Game g = {0};
    start(&g);
    g.spawn = 10;
    for (int i = 0; i < MAX_SHOTS; i++)
        g.shots[i] = (Entity){120,120,0,0,0,1};
    update(&g,0,0,1,0.01f);
    CHECK(0,g.fired);
    g.shots[8].type = 0;
    update(&g,0,0,1,0.2f);
    CHECK(1,g.shots[8].type);
    finish(&g);
}

TEST(LastLife) {
    Game g = {0};
    start(&g);
    g.lives = g.energy = 1;
    g.shots[0] = (Entity){320,420,0,0,0,2};
    update(&g,0,0,0,0.01f);
    CHECK(0,g.lives);
    update(&g,1,0,1,0.01f);
    CHECK(0,g.fired);
    start(&g);
    CHECK(3,g.lives);
    CHECK(3,g.energy);
    CHECK(0,g.score);
    finish(&g);
}

TEST(ActiveEnemies) {
    Game g = {0};
    start(&g);
    g.spawn = 10;
    g.foes[2] = (Entity){100,100,0,0,1,1};
    g.foes[MAX_FOES-1] = (Entity){250,150,0,0,1,2};
    g.shots[0] = (Entity){250,150,0,0,0,1};
    g.shots[1] = (Entity){100,100,0,0,0,1};
    update(&g,0,0,0,0.01f);
    CHECK(200,g.score);
    CHECK(0,g.foes[2].type);
    CHECK(0,g.foes[MAX_FOES-1].type);
    g.shots[0] = (Entity){250,150,0,0,0,1};
    update(&g,0,0,0,0.01f);
    CHECK(200,g.score);
    CHECK(1,g.shots[0].type);
    finish(&g);
}

TEST(BossFight) {
    Game g = {0};
    start(&g);
    g.kills = 12;
    update(&g,0,0,0,0.01f);
    CHECK(BOSS_HP,g.hp);
    CHECK(1,g.boss.type);
    g.warning = 0;
    g.boss.y = 106;
    g.boss.vx = 0;
    g.boss.timer = 2;
    for (int i=0;i<BOSS_HP;i++) {
        g.shots[0] = (Entity){320,106,0,0,0,1};
        update(&g,0,0,0,0.01f);
    }
    CHECK(0,g.boss.type);
    CHECK(2,g.wave);
    CHECK(1500,g.score);
    CHECK(0,g.kills);
    finish(&g);
}

TEST(TripleShot) {
    Game g = {0};
    start(&g);
    g.spawn = 20;
    g.drops[0] = g.player;
    update(&g,0,0,1,0.01f);
    CHECK(0,g.drops[0].type);
    CHECK(3,g.shots[0].type+g.shots[1].type+g.shots[2].type);
    CHECK(1,g.shots[1].vx < 0 && g.shots[2].vx > 0);
    for (int i=0;i<910;i++) update(&g,0,0,0,0.01f);
    update(&g,0,0,1,0.01f);
    CHECK(1,g.shots[0].type+g.shots[1].type+g.shots[2].type);
    finish(&g);
}

TEST(PerkPool) {
    Game g = {0};
    start(&g);
    g.spawn = 10;
    for (int i=1;i<=2;i++) {
        g.kills = i*4-1;
        g.foes[0] = (Entity){150,100,0,0,1,1};
        g.shots[0] = (Entity){150,100,0,0,0,1};
        update(&g,0,0,0,0.01f);
        CHECK(i,g.drops[0].type);
        g.drops[0].x = g.player.x;
        g.drops[0].y = g.player.y;
        update(&g,0,0,0,0.01f);
        CHECK(0,g.drops[0].type);
    }
    CHECK(4,g.lives);
    finish(&g);
}
