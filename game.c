// game.c - 벽돌깨기 게임 로직 (초기화)
#include "game.h"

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