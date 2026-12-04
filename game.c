// game.c - 벽돌깨기 게임 로직 (이동, 충돌 판정, 점수, 목숨)
#include "game.h"
#include <math.h>

// 공을 패들 위에 올려놓고 멈춘다
static void ResetBall(Game *g) {
    g->ball.pos.x = g->paddle.rect.x + g->paddle.rect.width / 2;
    g->ball.pos.y = g->paddle.rect.y - g->ball.radius;
    g->ball.vel = (Vector2){0, 0};
}

void InitGame(Game *g) {
    g->paddle.rect = (Rectangle){SCREEN_W / 2.0f - 50, SCREEN_H - 40, 100, 14};
    g->paddle.speed = 450;
    g->ball.radius = 8;

    // 줄마다 색을 다르게
    Color rowColors[BRICK_ROWS] = {RED, ORANGE, YELLOW, GREEN, SKYBLUE};
    float gap = 4, h = 20;
    float w = (SCREEN_W - 20 - gap * (BRICK_COLS - 1)) / BRICK_COLS;

    // 2중 for문으로 벽돌을 격자 모양으로 배치
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            g->bricks[r][c].rect = (Rectangle){10 + c * (w + gap), 60 + r * (h + gap), w, h};
            g->bricks[r][c].alive = true;
            g->bricks[r][c].color = rowColors[r];
        }
    }

    g->bricksLeft = BRICK_ROWS * BRICK_COLS;
    g->score = 0;
    g->lives = 3;
    g->state = STATE_READY;
    ResetBall(g);
}

// 방향키(또는 A, D)로 패들 이동. 화면 밖으로는 못 나가게 막는다
static void MovePaddle(Game *g, float dt) {
    Rectangle *p = &g->paddle.rect;
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) p->x -= g->paddle.speed * dt;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) p->x += g->paddle.speed * dt;
    if (p->x < 0) p->x = 0;
    if (p->x + p->width > SCREEN_W) p->x = SCREEN_W - p->width;
}

// 목숨 하나 잃기. 0이 되면 게임 오버, 아니면 다시 준비 상태
static void LoseLife(Game *g) {
    g->lives--;
    if (g->lives <= 0) {
        g->state = STATE_GAMEOVER;
    } else {
        g->state = STATE_READY;
        ResetBall(g);
    }
}

// 벽(왼쪽, 오른쪽, 위)에 부딪히면 튕기고, 바닥으로 떨어지면 목숨 감소
static void HitWalls(Game *g) {
    Ball *b = &g->ball;
    if (b->pos.x < b->radius) b->vel.x = fabsf(b->vel.x);
    if (b->pos.x > SCREEN_W - b->radius) b->vel.x = -fabsf(b->vel.x);
    if (b->pos.y < b->radius) b->vel.y = fabsf(b->vel.y);
    if (b->pos.y > SCREEN_H) LoseLife(g);
}

// 패들에 맞으면 위로 튕긴다. 패들의 맞은 위치에 따라 좌우 방향이 달라진다
static void HitPaddle(Game *g) {
    Ball *b = &g->ball;
    Rectangle p = g->paddle.rect;
    if (b->vel.y > 0 && CheckCollisionCircleRec(b->pos, b->radius, p)) {
        float center = p.x + p.width / 2;
        float offset = (b->pos.x - center) / (p.width / 2);  // -1(왼쪽 끝) ~ 1(오른쪽 끝)
        b->vel.x = offset * 350;
        b->vel.y = -fabsf(b->vel.y);
    }
}

// 벽돌에 맞으면 벽돌을 없애고 점수 +10. 한 프레임에 하나만 처리한다
static void HitBricks(Game *g) {
    Ball *b = &g->ball;
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            Brick *br = &g->bricks[r][c];
            if (br->alive && CheckCollisionCircleRec(b->pos, b->radius, br->rect)) {
                br->alive = false;
                g->bricksLeft--;
                g->score += 10;
                b->vel.y = -b->vel.y;
                if (g->bricksLeft == 0) g->state = STATE_WIN;
                return;
            }
        }
    }
}

void UpdateGame(Game *g, float dt) {
    // 게임 오버/클리어 상태: R 키로 다시 시작
    if (g->state == STATE_GAMEOVER || g->state == STATE_WIN) {
        if (IsKeyPressed(KEY_R)) InitGame(g);
        return;
    }

    MovePaddle(g, dt);

    // 준비 상태: 공이 패들을 따라다니다가 스페이스바를 누르면 발사
    if (g->state == STATE_READY) {
        ResetBall(g);
        if (IsKeyPressed(KEY_SPACE)) {
            g->ball.vel.x = GetRandomValue(0, 1) ? 200 : -200;
            g->ball.vel.y = -300;
            g->state = STATE_PLAY;
        }
        return;
    }

    // 진행 중: 공 이동 후 충돌 검사
    g->ball.pos.x += g->ball.vel.x * dt;
    g->ball.pos.y += g->ball.vel.y * dt;
    HitWalls(g);
    HitPaddle(g);
    HitBricks(g);
}