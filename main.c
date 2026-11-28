// main.c - 창 만들기, 메인 루프, 화면 그리기
#include "game.h"

// 화면 전체 그리기
static void DrawGame(const Game *g) {
    // 벽돌 (안 깨진 것만)
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            if (g->bricks[r][c].alive) DrawRectangleRec(g->bricks[r][c].rect, g->bricks[r][c].color);
        }
    }

    DrawRectangleRec(g->paddle.rect, RAYWHITE);       // 패들
    DrawCircleV(g->ball.pos, g->ball.radius, WHITE);  // 공
}

int main(void) {
    InitWindow(SCREEN_W, SCREEN_H, "벽돌깨기");
    SetTargetFPS(60);

    Game game;
    InitGame(&game);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground((Color){20, 20, 40, 255});
        DrawGame(&game);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}