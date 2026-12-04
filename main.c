// main.c - 창 만들기, 메인 루프, 화면 그리기
#include "game.h"

static Font font;  // 한글 폰트

// 윈도우 기본 한글 폰트(맑은 고딕)를 불러온다. 게임에서 쓰는 글자만 골라서 올린다
static Font LoadKoreanFont(void) {
    const char *text = "점수 스페이스바를 눌러 시작 게임 오버 R키로 다시 클리어! 0123456789";
    int count = 0;
    int *codepoints = LoadCodepoints(text, &count);
    Font f = LoadFontEx("C:/Windows/Fonts/malgun.ttf", 32, codepoints, count);
    UnloadCodepoints(codepoints);
    SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR);
    return f;
}

// 글자 쓰기
static void Txt(const char *text, float x, float y, float size, Color color) {
    DrawTextEx(font, text, (Vector2){x, y}, size, 1, color);
}

// 화면 가운데에 글자 쓰기
static void TxtCenter(const char *text, float y, float size, Color color) {
    Vector2 s = MeasureTextEx(font, text, size, 1);
    Txt(text, (SCREEN_W - s.x) / 2, y, size, color);
}

// 하트 모양 그리기: 원 2개 + 삼각형 1개
static void DrawHeart(float x, float y, float s, Color color) {
    DrawCircleV((Vector2){x - s / 2, y}, s / 2, color);
    DrawCircleV((Vector2){x + s / 2, y}, s / 2, color);
    Vector2 a = {x - s, y + s * 0.2f};
    Vector2 b = {x + s, y + s * 0.2f};
    Vector2 c = {x, y + s * 1.3f};
    DrawTriangle(a, b, c, color);  // 점을 감는 방향에 따라 안 보일 수 있어서
    DrawTriangle(a, c, b, color);  // 반대 방향으로도 한 번 더 그린다
}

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

    // 점수(왼쪽 위)와 목숨(오른쪽 위, 하트)
    Txt(TextFormat("점수 %d", g->score), 10, 10, 24, WHITE);
    for (int i = 0; i < g->lives; i++) DrawHeart(SCREEN_W - 30 - i * 34, 22, 10, RED);

    // 상태별 안내 문구
    if (g->state == STATE_READY) {
        TxtCenter("스페이스바를 눌러 시작", 300, 28, YELLOW);
    } else if (g->state == STATE_GAMEOVER) {
        TxtCenter("게임 오버", 200, 48, RED);
        TxtCenter("R키로 다시 시작", 270, 24, WHITE);
    } else if (g->state == STATE_WIN) {
        TxtCenter("클리어!", 200, 48, GOLD);
        TxtCenter("R키로 다시 시작", 270, 24, WHITE);
    }
}

int main(void) {
    InitWindow(SCREEN_W, SCREEN_H, "벽돌깨기");
    SetTargetFPS(60);
    font = LoadKoreanFont();

    Game game;
    InitGame(&game);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();  // 이전 프레임과의 시간 차이(초)
        if (dt > 0.05f) dt = 0.05f;

        UpdateGame(&game, dt);

        BeginDrawing();
        ClearBackground((Color){20, 20, 40, 255});
        DrawGame(&game);
        EndDrawing();
    }

    UnloadFont(font);
    CloseWindow();
    return 0;
}