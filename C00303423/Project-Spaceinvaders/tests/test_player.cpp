#include "test_helpers.h"
using namespace testutil;

TEST(Player, StartsCentredWithFullLives) {
    GameConfig cfg = defaultCfg();
    Player p(cfg);
    EXPECT_FLOAT_EQ(p.x(), (cfg.worldWidth - cfg.playerWidth) / 2.f);
    EXPECT_EQ(p.lives(), cfg.playerLives);
    EXPECT_TRUE(p.isAlive());
    EXPECT_FLOAT_EQ(p.bounds().w, cfg.playerWidth);
}

TEST(Player, MovesBySpeedAndReturnsToStart) {
    GameConfig cfg = defaultCfg();
    Player p(cfg);
    const float x0 = p.x();
    p.moveLeft();
    EXPECT_FLOAT_EQ(p.x(), x0 - cfg.playerSpeed);
    p.moveRight();
    EXPECT_FLOAT_EQ(p.x(), x0);
    p.moveRight();
    EXPECT_FLOAT_EQ(p.x(), x0 + cfg.playerSpeed);
}

TEST(Player, ClampedAtBothWallsIncludingPartialSteps) {
    GameConfig cfg = defaultCfg();
    Player p(cfg);
    for (int i = 0; i < 1000; ++i) p.moveLeft();
    EXPECT_FLOAT_EQ(p.x(), 0.f);                                   // reaches left wall exactly
    for (int i = 0; i < 1000; ++i) p.moveRight();
    EXPECT_FLOAT_EQ(p.x(), cfg.worldWidth - cfg.playerWidth);      // reaches right wall exactly

    cfg.playerSpeed = 7.f;                                          // 375 is not a multiple of 7
    Player q(cfg);
    for (int i = 0; i < 100; ++i) q.moveLeft();
    EXPECT_FLOAT_EQ(q.x(), 0.f);                                    // clamped, not rejected
}

TEST(Player, LivesLoseAddResetAndNeverNegative) {
    GameConfig cfg = defaultCfg();
    Player p(cfg);
    p.loseLife();
    EXPECT_EQ(p.lives(), cfg.playerLives - 1);
    p.addLife();
    EXPECT_EQ(p.lives(), cfg.playerLives);
    for (int i = 0; i < cfg.playerLives + 5; ++i) p.loseLife();
    EXPECT_EQ(p.lives(), 0);                                        // never negative
    EXPECT_FALSE(p.isAlive());
    p.moveLeft();
    p.reset();
    EXPECT_EQ(p.lives(), cfg.playerLives);
    EXPECT_FLOAT_EQ(p.x(), (cfg.worldWidth - cfg.playerWidth) / 2.f);
}
