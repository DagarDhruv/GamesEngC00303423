#pragma once

namespace si {


struct GameConfig {
    float worldWidth  = 800.f;
    float worldHeight = 600.f;

    // Player
    float playerWidth  = 50.f;
    float playerHeight = 30.f;
    float playerSpeed  = 5.f;
    int   playerLives  = 3;

    // Bullets
    float bulletWidth        = 4.f;
    float bulletHeight       = 12.f;
    float playerBulletSpeed  = 10.f;
    float enemyBulletSpeed   = 5.f;
    int   maxEnemyBullets    = 3;

    // Invader formation
    int   invaderRows        = 3;
    int   invaderCols        = 5;
    float invaderWidth       = 40.f;
    float invaderHeight      = 30.f;
    float invaderSpacingX    = 60.f;   // distance between left edges
    float invaderSpacingY    = 40.f;   // distance between top edges
    float invaderStartX      = 50.f;
    float invaderStartY      = 50.f;
    float invaderStepX       = 10.f;   // horizontal move per formation step
    float invaderDropY       = 20.f;   // drop when an edge is reached
    int   invaderMoveInterval = 1;     // formation moves every N calls to update()

    // Scoring
    int extraLifeEvery = 1500;         // 0 disables extra lives
};

}
