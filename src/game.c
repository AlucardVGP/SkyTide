#include "game.h"
#include "xvector.h"
#include <stdlib.h>
#include <math.h>

static Entity *available(Entity *items, int count) {
    for (int i = 0; i < count; i++)
        if (!items[i].type) return &items[i];
    return NULL;
}

static int overlaps(Entity a, Entity b, int w, int h) {
    return fabsf(a.x - b.x) < w && fabsf(a.y - b.y) < h;
}

static void island(Entity *e, float y) {
    *e = (Entity){32 + rand() % 576, y, 0, 0, 0, 1 + rand() % 3};
}

void finish(Game *g) {
    if (g->activeFoes) xvector_destroy(&g->activeFoes);
}

void start(Game *g) {
    finish(g);
    *g = (Game){0};
    g->activeFoes = xvector_new_cap(MAX_FOES);
    g->player = (Entity){320, 420, 0, 0, 0, 1};
    g->wave = 1;
    g->lives = 3;
    g->energy = 3;
    for (int i = 0; i < 7; i++) island(&g->islands[i], i * 80 - 40);
}

static void explode(Game *g, Entity target, int big) {
    Entity *e = available(g->explosions, MAX_FX);
    if (e) *e = (Entity){target.x, target.y, 0, 0, 0, big ? 2 : 1};
    g->boom |= big ? 2 : 1;
}

static void damage(Game *g) {
    Entity *p = &g->player;
    if (p->timer > 0) return;
    if (--g->energy == 0) {
        explode(g, *p, 1);
        g->lives--;
        g->energy = g->lives ? 3 : 0;
        p->timer = 3;
        g->locked = 1;
        p->x = 320;
        p->y = 420;
    } else {
        p->timer = 0.35f;
        explode(g, *p, 0);
    }
}

static void fireShot(Game *g, Entity from, int friendly, float vx) {
    Entity *s = available(g->shots, MAX_SHOTS);
    if (!s) return;
    *s = (Entity){from.x, from.y + (friendly ? -16 : 16), vx,
                  friendly ? -360 : 170, 0, friendly ? 1 : 2};
    g->fired = 1;
}

static void dropBonus(Game *g, Entity enemy) {
    if (g->kills % 4) return;
    Entity *item = available(g->drops, MAX_DROPS);
    if (item) *item = (Entity){enemy.x, enemy.y, 0, 85, 0, g->kills % 8 ? 1 : 2};
}

static void moveDrops(Game *g, float dt) {
    g->power -= dt;
    for (int i = 0; i < MAX_DROPS; i++) {
        Entity *item = &g->drops[i];
        if (!item->type) continue;
        item->y += item->vy * dt;
        if (item->y > HEIGHT + 16) item->type = 0;
        else if (!g->locked && overlaps(*item, g->player, 26, 26)) {
            if (item->type == 1) g->power = 9;
            else g->lives++;
            g->picked = item->type;
            item->type = 0;
        }
    }
}

static void moveBoss(Game *g, float dt) {
    Entity *b = &g->boss;
    g->flash -= dt;
    if (!b->type && g->kills >= 12) {
        *b = (Entity){320, -64, 105, 0, 0.6f, 1};
        g->hp = BOSS_HP;
        g->warning = 1.4f;
    }
    if (!b->type) return;
    if (g->warning > 0) {
        g->warning -= dt;
        return;
    }
    if (b->y < 106) b->y += 90 * dt;
    else {
        b->x += b->vx * dt;
        if (b->x < 75 || b->x > WIDTH - 75) b->vx = -b->vx;
        b->timer -= dt;
        if (b->timer <= 0) {
            float aim = fmaxf(-100, fminf(100, (g->player.x - b->x) * 0.5f));
            Entity nose = *b;
            nose.y += 24;
            int spread = g->hp > BOSS_HP/2 ? 1 : 2;
            for (int i = -spread; i <= spread; i++)
                fireShot(g, nose, 0, aim + i * 75);
            b->timer = spread == 1 ? 1.15f : 0.85f;
        }
    }
    if (overlaps(*b, g->player, 65, 46)) damage(g);
}

static void hitBoss(Game *g) {
    g->flash = 0.08f;
    if (--g->hp) return;
    for (int i = -1; i <= 1; i++) {
        Entity part = g->boss;
        part.x += 38 * i;
        explode(g, part, 1);
    }
    g->boss.type = 0;
    g->score += 1500;
    g->wave++;
    g->kills = 0;
    g->spawn = 1.6f;
    for (int i = 0; i < MAX_SHOTS; i++)
        if (g->shots[i].type == 2) g->shots[i].type = 0;
}

static void moveEnemies(Game *g, float dt) {
    g->activeFoes->count = 0;
    g->spawn -= dt;
    if (!g->boss.type && g->spawn <= 0) {
        Entity *e = available(g->foes, MAX_FOES);
        if (e) {
            int kind = rand() % 3 + 1;
            *e = (Entity){25 + rand() % 590, -20, (kind - 2) * 65,
                          72 + rand() % 42, 0.6f, kind};
        }
        g->spawn = fmaxf(0.5f, 0.78f - 0.04f*(g->wave-1));
    }
    for (int i = 0; i < MAX_FOES; i++) {
        Entity *e = &g->foes[i];
        if (!e->type) continue;
        e->x += e->vx * dt;
        e->y += e->vy * dt;
        if (e->x < 18 || e->x > 622) e->vx = -e->vx;
        if (e->y > 500) e->type = 0;
        else if (overlaps(*e, g->player, 25, 24)) {
            explode(g, *e, 0);
            e->type = 0;
            damage(g);
        } else if ((e->timer -= dt) <= 0) {
            fireShot(g, *e, 0, 0);
            e->timer = 1.65f;
        }
        if (e->type) xvector_add(g->activeFoes, e);
    }
}

static void moveShots(Game *g, float dt) {
    for (int i = 0; i < MAX_SHOTS; i++) {
        Entity *s = &g->shots[i];
        if (!s->type) continue;
        s->x += dt * s->vx;
        s->y += dt * s->vy;
        if (s->y < -10 || s->y > 490 || s->x < -10 || s->x > WIDTH + 10) s->type = 0;
    }
    for (int i = 0; i < MAX_SHOTS; i++) {
        Entity *s = &g->shots[i];
        if (s->type != 1) continue;
        for (int j = 0; j < MAX_SHOTS; j++) {
            Entity *other = &g->shots[j];
            if (other->type == 2 && overlaps(*s, *other, 7, 11)) {
                s->type = other->type = 0;
                break;
            }
        }
        if (s->type && g->boss.type && overlaps(*s, g->boss, 56, 41)) {
            s->type = 0;
            hitBoss(g);
        }
        for (int j = 0; s->type && j < xvector_size(g->activeFoes); j++) {
            Entity *e = xvector_at(g->activeFoes, j);
            if (e->type && overlaps(*s, *e, 15, 18)) {
                explode(g, *e, 0);
                s->type = e->type = 0;
                g->score += 100;
                g->kills++;
                dropBonus(g, *e);
            }
        }
    }
    for (int i = 0; i < MAX_SHOTS; i++) {
        Entity *s = &g->shots[i];
        if (s->type == 2 && overlaps(*s, g->player, 15, 16)) {
            s->type = 0;
            damage(g);
        }
    }
}

void update(Game *g, int dx, int dy, int fire, float dt) {
    g->picked = g->fired = g->boom = 0;
    if (!g->lives) return;
    g->time += dt;
    for (int i = 0; i < 7; i++) {
        Entity *e = &g->islands[i];
        e->y += dt * 48;
        if (e->y > 520) island(e, -40);
    }
    for (int i = 0; i < MAX_FX; i++) {
        Entity *e = &g->explosions[i];
        if (e->type && (e->timer += dt) >= 0.42f) e->type = 0;
    }
    Entity *p = &g->player;
    p->timer -= dt;
    moveDrops(g, dt);
    g->cooldown -= dt;
    if (p->timer <= 0 || !g->locked) {
        g->locked = 0;
        float speed = (dx && dy ? 155 : 220) * dt;
        p->x = fminf(624, fmaxf(16, p->x + dx * speed));
        p->y = fminf(464, fmaxf(48, p->y + dy * speed));
        if (fire && g->cooldown <= 0) {
            fireShot(g, *p, 1, 0);
            if (g->power > 0) {
                fireShot(g, *p, 1, -115);
                fireShot(g, *p, 1, 115);
            }
            g->cooldown = 0.17f;
        }
    }
    moveBoss(g, dt);
    moveEnemies(g, dt);
    moveShots(g, dt);
}
