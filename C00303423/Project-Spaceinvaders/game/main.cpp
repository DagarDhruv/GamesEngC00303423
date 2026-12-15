#include <cstdlib>
#include <ctime>
#include <string>
#include "raylib.h"
#include "invaders/Game.h"

using namespace si;

namespace {

constexpr int kFps = 60;

GameConfig makeConfig() {
    GameConfig c;
    c.invaderMoveInterval = 18;
    c.invaderStepX        = 12.f;
    c.extraLifeEvery      = 1500;
    return c;
}

Color rowColor(int row) {
    switch (row) {
        case 0:  return Color{255, 90, 90, 255};
        case 1:  return Color{255, 200, 60, 255};
        default: return Color{90, 220, 120, 255};
    }
}

void drawCentered(const char* text, int y, int size, Color c) {
    DrawText(text, (GetScreenWidth() - MeasureText(text, size)) / 2, y, size, c);
}

}  // namespace

int main() {
    const GameConfig cfg = makeConfig();
    Game game(cfg);
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    InitWindow(static_cast<int>(cfg.worldWidth), static_cast<int>(cfg.worldHeight), "Space Invaders");
    SetTargetFPS(kFps);
    SetExitKey(KEY_ESCAPE);

    int enemyFireTimer = 0;

    while (!WindowShouldClose()) {
        if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A)) game.movePlayerLeft();
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) game.movePlayerRight();
        if (IsKeyPressed(KEY_SPACE)) game.firePlayer();

        if (IsKeyPressed(KEY_P)) {
            if (!game.pause()) game.resume();
        }
        if (IsKeyPressed(KEY_R) || IsKeyPressed(KEY_ENTER)) game.restart();

        if (game.state() == GameState::Playing && ++enemyFireTimer >= 45) {
            enemyFireTimer = 0;
            game.enemyFire(std::rand() % game.formation().cols());
        }

        game.update();

        BeginDrawing();
        ClearBackground(Color{10, 10, 25, 255});

        for (const auto& inv : game.formation().invaders()) {
            if (!inv.alive) continue;
            DrawRectangle(static_cast<int>(inv.bounds.x), static_cast<int>(inv.bounds.y),
                          static_cast<int>(inv.bounds.w), static_cast<int>(inv.bounds.h),
                          rowColor(inv.row));
        }

        const Rect p = game.player().bounds();
        DrawRectangle(static_cast<int>(p.x), static_cast<int>(p.y),
                      static_cast<int>(p.w), static_cast<int>(p.h), Color{80, 170, 255, 255});

        for (const auto& b : game.bullets()) {
            if (!b.active()) continue;
            const Rect r = b.bounds();
            DrawRectangle(static_cast<int>(r.x), static_cast<int>(r.y),
                          static_cast<int>(r.w), static_cast<int>(r.h),
                          b.fromPlayer() ? WHITE : Color{255, 120, 255, 255});
        }

        DrawText(TextFormat("SCORE %d", game.score()), 12, 10, 24, RAYWHITE);
        DrawText(TextFormat("LIVES %d", game.lives()), static_cast<int>(cfg.worldWidth) - 130, 10, 24, RAYWHITE);

        switch (game.state()) {
            case GameState::Paused:
                drawCentered("PAUSED", 250, 50, YELLOW);
                drawCentered("press P to resume", 310, 22, RAYWHITE);
                break;
            case GameState::Won:
                drawCentered("YOU WIN!", 250, 60, GREEN);
                drawCentered(TextFormat("final score %d  -  press R to play again", game.score()), 320, 22, RAYWHITE);
                break;
            case GameState::GameOver:
                drawCentered("GAME OVER", 250, 60, RED);
                drawCentered(TextFormat("final score %d  -  press R to try again", game.score()), 320, 22, RAYWHITE);
                break;
            case GameState::Playing:
                break;
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
