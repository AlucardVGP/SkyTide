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

static void fireShot(Game *g, Entity from, int friendly) {
    Entity *s = available(g->shots, MAX_SHOTS);
    if (!s) return;
    *s = (Entity){from.x, from.y + (friendly ? -16 : 16), 0,
                  friendly ? -360 : 170, 0, friendly ? 1 : 2};
    g->fired = 1;
}

static void moveEnemies(Game *g, float dt) {
    g->activeFoes->count = 0;
    g->spawn -= dt;
    if (g->spawn <= 0) {
        Entity *e = available(g->foes, MAX_FOES);
        if (e) {
            int kind = rand() % 3 + 1;
            *e = (Entity){25 + rand() % 590, -20, (kind - 2) * 65,
                          72 + rand() % 42, 0.6f, kind};
        }
        g->spawn = 0.78f;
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
            fireShot(g, *e, 0);
            e->timer = 1.65f;
        }
        if (e->type) xvector_add(g->activeFoes, e);
    }
}

static void moveShots(Game *g, float dt) {
    for (int i = 0; i < MAX_SHOTS; i++) {
        Entity *s = &g->shots[i];
        if (!s->type) continue;
        s->y += dt * s->vy;
        if (s->y < -10 || s->y > 490) s->type = 0;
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
        for (int j = 0; s->type && j < xvector_size(g->activeFoes); j++) {
            Entity *e = xvector_at(g->activeFoes, j);
            if (e->type && overlaps(*s, *e, 15, 18)) {
                explode(g, *e, 0);
                s->type = e->type = 0;
                g->score += 100;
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
    g->fired = g->boom = 0;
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
    g->cooldown -= dt;
    if (p->timer <= 0 || !g->locked) {
        g->locked = 0;
        float speed = (dx && dy ? 155 : 220) * dt;
        p->x = fminf(624, fmaxf(16, p->x + dx * speed));
        p->y = fminf(464, fmaxf(48, p->y + dy * speed));
        if (fire && g->cooldown <= 0) {
            fireShot(g, *p, 1);
            g->cooldown = 0.17f;
        }
    }
    moveEnemies(g, dt);
    moveShots(g, dt);
}
