#include "test_helpers.h"
using namespace testutil;

// REG-01 wall off-by-one; REG-02 touching is not a hit; REG-03 a miss does not score
TEST(Regression, REG01_03_WallsTouchingAndMisses) {
    GameConfig cfg = defaultCfg();
    Game g(cfg);
    for (int i = 0; i < 500; ++i) g.movePlayerRight();
    EXPECT_FLOAT_EQ(g.player().bounds().x + g.player().bounds().w, cfg.worldWidth);
    for (int i = 0; i < 500; ++i) g.movePlayerLeft();
    EXPECT_FLOAT_EQ(g.player().bounds().x, 0.f);

    Game t(cfg);
    const Rect inv = t.formation().invaders()[0].bounds;
    t.addBullet(Bullet(Rect{inv.x + inv.w, inv.y, 4.f, 4.f}, 0.f, true));   // touches right edge only
    t.update();
    EXPECT_EQ(t.formation().aliveCount(), 15);

    Game m(cfg);
    m.firePlayer();                                         // fired into the gap between columns
    for (int i = 0; i < 100; ++i) m.update();
    EXPECT_EQ(m.score(), 0);
}

// REG-04 restart clears score and bonus-life progress; REG-05 lives never negative
TEST(Regression, REG04_05_RestartClearsEverything) {
    GameConfig cfg = defaultCfg();
    cfg.extraLifeEvery = 50;
    Game g(cfg);
    g.addBullet(bulletOn(g, 0)); g.update();                // 30
    g.addBullet(bulletOn(g, 1)); g.update();                // 60 -> bonus life, next at 100
    forceLose(g);
    for (int i = 0; i < 10; ++i) g.player().loseLife();
    EXPECT_EQ(g.lives(), 0);
    g.restart();
    EXPECT_EQ(g.score(), 0);
    EXPECT_EQ(g.lives(), cfg.playerLives);
    g.addBullet(bulletOn(g, 0)); g.update();
    g.addBullet(bulletOn(g, 1)); g.update();                // threshold must be back at 50
    EXPECT_EQ(g.lives(), cfg.playerLives + 1);
}

// REG-06 formation never leaves the world sideways; REG-07 lose has priority over win
TEST(Regression, REG06_07_FormationBoundsAndLosePriority) {
    GameConfig cfg = defaultCfg();
    cfg.worldHeight = 5000.f;                               // room so the game doesn't end early
    Game g(cfg);
    for (int i = 0; i < 400; ++i) {
        g.update();
        for (const auto& inv : g.formation().invaders()) {
            ASSERT_GE(inv.bounds.x, 0.f) << "tick " << i;
            ASSERT_LE(inv.bounds.x + inv.bounds.w, cfg.worldWidth) << "tick " << i;
        }
    }
    Game h(defaultCfg());
    killAllInvaders(h);
    while (h.player().isAlive()) h.player().loseLife();
    h.update();
    EXPECT_EQ(h.state(), GameState::GameOver);
}
