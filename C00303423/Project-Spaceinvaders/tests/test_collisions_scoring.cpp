#include "test_helpers.h"
using namespace testutil;

TEST(Collisions, PlayerBulletKillsConsumesAndMissesCorrectly) {
    Game g(defaultCfg());
    g.addBullet(bulletOn(g, 0));
    g.update();
    EXPECT_FALSE(g.formation().invaders()[0].alive);
    EXPECT_EQ(g.formation().aliveCount(), 14);
    EXPECT_TRUE(g.bullets().empty());                       // bullet consumed

    g.addBullet(Bullet(Rect{790, 300, 4, 4}, 0.f, true));   // empty space: miss
    g.update();
    EXPECT_EQ(g.formation().aliveCount(), 14);
    EXPECT_EQ(g.score(), 30);                               // unchanged by the miss
    EXPECT_EQ(g.activePlayerBullets(), 1);

    Game h(defaultCfg());                                   // dead invaders cannot be hit again
    h.formation().kill(0);
    h.addBullet(bulletOn(h, 0));
    h.update();
    EXPECT_EQ(h.score(), 0);
    EXPECT_EQ(h.activePlayerBullets(), 1);

    Game e(defaultCfg());                                   // enemy bullets never kill invaders
    const Rect b = e.formation().invaders()[0].bounds;
    e.addBullet(Bullet(Rect{b.x + 5, b.y + 5, 4, 4}, 0.f, false));
    e.update();
    EXPECT_EQ(e.formation().aliveCount(), 15);
}

TEST(Collisions, OneBulletKillsOnlyOneOverlappingInvader) {
    GameConfig c = defaultCfg();
    c.invaderSpacingX = 20.f;                               // neighbours overlap each other
    Game g(c);
    const Rect a = g.formation().invaders()[0].bounds;
    g.addBullet(Bullet(Rect{a.x + 25.f, a.y + 5.f, 4.f, 4.f}, 0.f, true));
    g.update();
    EXPECT_EQ(g.formation().aliveCount(), 14);
    EXPECT_EQ(g.score(), 30);
}

TEST(Collisions, EnemyBulletCostsLifeAndLastLifeEndsGame) {
    GameConfig cfg = defaultCfg();
    Game g(cfg);
    const Rect p = g.player().bounds();
    g.addBullet(Bullet(Rect{p.x + 10, p.y + 5, 4, 4}, 0.f, false));
    g.update();
    EXPECT_EQ(g.lives(), cfg.playerLives - 1);
    EXPECT_EQ(g.state(), GameState::Playing);
    EXPECT_EQ(g.activeEnemyBullets(), 0);

    g.addBullet(Bullet(Rect{5, 300, 4, 4}, 0.f, false));    // miss
    g.addBullet(Bullet(Rect{p.x + 10, p.y + 5, 4, 4}, 0.f, true));   // player bullet ignores player
    g.update();
    EXPECT_EQ(g.lives(), cfg.playerLives - 1);

    g.player().loseLife();                                  // one life left
    g.addBullet(Bullet(Rect{p.x + 10, p.y + 5, 4, 4}, 0.f, false));
    g.update();
    EXPECT_EQ(g.lives(), 0);
    EXPECT_EQ(g.state(), GameState::GameOver);
}

TEST(Collisions, InvadersReachingPlayerLineBoundary) {
    Game g(defaultCfg());
    const float gap = g.player().bounds().y - g.formation().lowestBottom();
    g.formation().translate(0.f, gap - 1.f);                // 1px clearance
    g.update();
    EXPECT_EQ(g.state(), GameState::Playing);
    g.formation().translate(0.f, 1.f);                      // bottom == player top
    g.update();
    EXPECT_EQ(g.state(), GameState::GameOver);
}

TEST(Scoring, PointsPerRowAccumulateAndNeverDecrease) {
    Game g(defaultCfg());
    g.addBullet(bulletOn(g, 0));  g.update();               // row 0 -> 30
    EXPECT_EQ(g.score(), 30);
    g.addBullet(bulletOn(g, 6));  g.update();               // row 1 -> 20
    EXPECT_EQ(g.score(), 50);
    g.addBullet(bulletOn(g, 12)); g.update();               // row 2 -> 10
    EXPECT_EQ(g.score(), 60);

    const Rect p = g.player().bounds();                     // player getting hit keeps score
    g.addBullet(Bullet(Rect{p.x + 10, p.y + 5, 4, 4}, 0.f, false));
    g.update();
    EXPECT_EQ(g.score(), 60);

    Game full(defaultCfg());                                // clearing everything -> max score + win
    for (std::size_t i = 0; i < 15; ++i) { full.addBullet(bulletOn(full, i)); full.update(); }
    EXPECT_EQ(full.score(), 5 * 30 + 5 * 20 + 5 * 10);
    EXPECT_EQ(full.state(), GameState::Won);
}

TEST(Scoring, ExtraLivesAtThresholdsOnlyOnce) {
    GameConfig cfg = defaultCfg();
    cfg.extraLifeEvery = 50;
    Game g(cfg);
    g.addBullet(bulletOn(g, 0)); g.update();                // 30: no bonus
    EXPECT_EQ(g.lives(), cfg.playerLives);
    g.addBullet(bulletOn(g, 1)); g.update();                // 60: crosses 50
    EXPECT_EQ(g.lives(), cfg.playerLives + 1);
    g.addBullet(bulletOn(g, 5)); g.update();                // 80: still below 100
    EXPECT_EQ(g.lives(), cfg.playerLives + 1);
    g.addBullet(bulletOn(g, 2)); g.update();                // 110: crosses 100
    EXPECT_EQ(g.lives(), cfg.playerLives + 2);

    Game off(defaultCfg());                                 // 0 disables extra lives
    for (std::size_t i = 0; i < 5; ++i) { off.addBullet(bulletOn(off, i)); off.update(); }
    EXPECT_EQ(off.lives(), defaultCfg().playerLives);
}
