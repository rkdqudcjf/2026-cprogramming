// game.h - 벽돌깨기 공용 헤더 (상수, 구조체, 함수 선언)
#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include <stdbool.h>

#define SCREEN_W 640
#define SCREEN_H 480
#define BRICK_ROWS 5   // 벽돌 줄 수
#define BRICK_COLS 10  // 벽돌 칸 수

// 게임 상태: 준비(공이 패들 위) / 진행 중 / 게임 오버 / 클리어
typedef enum { STATE_READY, STATE_PLAY, STATE_GAMEOVER, STATE_WIN } GameState;

// 패들(공을 튕기는 막대)
typedef struct {
    Rectangle rect;  // 위치와 크기
    float speed;     // 이동 속도
} Paddle;

// 공
typedef struct {
    Vector2 pos;     // 중심 좌표
    Vector2 vel;     // 속도 (x, y 방향)
    float radius;    // 반지름
} Ball;

// 벽돌
typedef struct {
    Rectangle rect;
    bool alive;      // true면 아직 안 깨진 벽돌
    Color color;
} Brick;

// 게임 전체 데이터를 하나로 묶은 구조체
typedef struct {
    Paddle paddle;
    Ball ball;
    Brick bricks[BRICK_ROWS][BRICK_COLS];  // 2차원 배열
    int bricksLeft;  // 남은 벽돌 수
    int score;
    int lives;       // 남은 목숨
    GameState state;
} Game;

void InitGame(Game *g);               // 게임 처음 상태로 만들기
void UpdateGame(Game *g, float dt);   // 한 프레임 동안의 게임 로직 처리

#endif