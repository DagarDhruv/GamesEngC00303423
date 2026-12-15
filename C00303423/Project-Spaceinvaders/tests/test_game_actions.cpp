#include "test_helpers.h"
using namespace testutil;

TEST(GameActions, StartsPlayingWithCleanState) {
    GameConfig cfg = defaultCfg();
    Game g(cfg);
    EXPECT_EQ(g.state(), GameState::Playing);
    EXPECT_EQ(g.score(), 0);
    EXPECT_EQ(g.lives(), cfg.playerLives);
    EXPECT_TRUE(g.bullets().empty());
}

TEST(GameActions, PlayerMovesOnlyWhilePlaying) {
    GameConfig cfg = defaultCfg();
    Game g(cfg);
    const float x0 = g.player().x();
    g.movePlayerLeft();
    EXPECT_FLOAT_EQ(g.player().x(), x0 - cfg.playerSpeed);
    g.movePlayerRight();
    g.movePlayerRight();
    EXPECT_FLOAT_EQ(g.player().x(), x0 + cfg.playerSpeed);

    g.pause();                                              // paused
    const float x1 = g.player().x();
    g.movePlayerLeft(); g.movePlayerRight();
    EXPECT_FLOAT_EQ(g.player().x(), x1);

    Game lost(cfg);  forceLose(lost);                       // game over
    const float x2 = lost.player().x();
    lost.movePlayerLeft(); lost.movePlayerRight();
    EXPECT_FLOAT_EQ(lost.player().x(), x2);

    Game won(cfg);   forceWin(won);                         // won
    const float x3 = won.player().x();
    won.movePlayerLeft(); won.movePlayerRight();
    EXPECT_FLOAT_EQ(won.player().x(), x3);
}

TEST(GameActions, PlayerShootingRules) {
    GameConfig cfg = defaultCfg();
    Game g(cfg);
    ASSERT_TRUE(g.firePlayer());
    ASSERT_EQ(g.bullets().size(), 1u);
    const Rect p = g.player().bounds();
    const Bullet& b = g.bullets()[0];
    EXPECT_TRUE(b.fromPlayer());
    EXPECT_FLOAT_EQ(b.bounds().x + b.bounds().w / 2.f, p.x + p.w / 2.f);   // above centre
    EXPECT_FLOAT_EQ(b.bounds().y + b.bounds().h, p.y);

    EXPECT_FALSE(g.firePlayer());                           // one bullet at a time
    EXPECT_EQ(g.activePlayerBullets(), 1);

    const float y0 = b.bounds().y;
    g.update();
    EXPECT_FLOAT_EQ(g.bullets()[0].bounds().y, y0 - cfg.playerBulletSpeed);

    for (int i = 0; i < 100; ++i) g.update();               // flies off the top
    EXPECT_TRUE(g.bullets().empty());                       // and is removed
    EXPECT_TRUE(g.firePlayer());                            // can shoot again

    Game paused(cfg);
    paused.pause();
    EXPECT_FALSE(paused.firePlayer());
    EXPECT_TRUE(paused.bullets().empty());
}

TEST(GameActions, EnemyFireRules) {
    GameConfig cfg = defaultCfg();
    Game g(cfg);
    ASSERT_TRUE(g.enemyFire(2));
    const Bullet& b = g.bullets()[0];
    const Rect inv = g.formation().invaders()[static_cast<std::size_t>(2 * cfg.invaderCols + 2)].bounds;
    EXPECT_FALSE(b.fromPlayer());
    EXPECT_FLOAT_EQ(b.bounds().y, inv.y + inv.h);           // leaves from lowest invader

    const float y0 = b.bounds().y;
    g.update();
    EXPECT_FLOAT_EQ(g.bullets()[0].bounds().y, y0 + cfg.enemyBulletSpeed);

    EXPECT_TRUE(g.enemyFire(0));
    EXPECT_TRUE(g.enemyFire(1));
    EXPECT_FALSE(g.enemyFire(4));                           // max bullets reached
    EXPECT_EQ(g.activeEnemyBullets(), cfg.maxEnemyBullets);

    Game h(cfg);
    EXPECT_FALSE(h.enemyFire(-1));                          // invalid columns
    EXPECT_FALSE(h.enemyFire(cfg.invaderCols));
    for (int r = 0; r < cfg.invaderRows; ++r) h.formation().kill(static_cast<std::size_t>(r * cfg.invaderCols));
    EXPECT_FALSE(h.enemyFire(0));                           // empty column
    h.pause();
    EXPECT_FALSE(h.enemyFire(1));                           // paused
}

TEST(GameActions, FormationTimingAndPauseFreezesSimulation) {
    GameConfig cfg = defaultCfg();
    cfg.invaderMoveInterval = 3;
    Game g(cfg);
    const float x0 = g.formation().invaders()[0].bounds.x;
    g.update(); g.update();
    EXPECT_FLOAT_EQ(g.formation().invaders()[0].bounds.x, x0);                    // ticks 1-2: still
    g.update();
    EXPECT_FLOAT_EQ(g.formation().invaders()[0].bounds.x, x0 + cfg.invaderStepX); // tick 3: moves

    Game p(defaultCfg());
    p.firePlayer();
    p.enemyFire(0);
    p.pause();
    const float by = p.bullets()[0].bounds().y, ey = p.bullets()[1].bounds().y;
    const float ix = p.formation().invaders()[0].bounds.x;
    for (int i = 0; i < 5; ++i) p.update();
    EXPECT_FLOAT_EQ(p.bullets()[0].bounds().y, by);
    EXPECT_FLOAT_EQ(p.bullets()[1].bounds().y, ey);
    EXPECT_FLOAT_EQ(p.formation().invaders()[0].bounds.x, ix);
}

TEST(GameActions, BulletCountersIgnoreInactiveAndSeparateOwners) {
    Game g(defaultCfg());
    Bullet deadPlayer(Rect{0, 0, 4, 4}, 0.f, true);   deadPlayer.deactivate();
    Bullet deadEnemy (Rect{0, 0, 4, 4}, 0.f, false);  deadEnemy.deactivate();
    g.addBullet(deadPlayer);
    g.addBullet(deadEnemy);
    g.addBullet(Bullet(Rect{0, 0, 4, 4}, 0.f, true));
    g.addBullet(Bullet(Rect{0, 0, 4, 4}, 0.f, false));
    EXPECT_EQ(g.activePlayerBullets(), 1);
    EXPECT_EQ(g.activeEnemyBullets(), 1);
}
