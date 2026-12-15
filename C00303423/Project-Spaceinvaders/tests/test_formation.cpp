#include "test_helpers.h"
using namespace testutil;

namespace { constexpr float kRightEdgeShift = 800.f - 330.f; }  // moves rightmost edge (330) to the wall (800)

TEST(Formation, GridLayoutAndPointsPerRow) {
    GameConfig cfg = defaultCfg();
    InvaderFormation f(cfg);
    EXPECT_EQ(f.invaders().size(), 15u);
    EXPECT_EQ(f.aliveCount(), 15);
    EXPECT_FALSE(f.allDead());
    EXPECT_FLOAT_EQ(f.invaders()[1].bounds.x, cfg.invaderStartX + cfg.invaderSpacingX);
    EXPECT_FLOAT_EQ(f.invaders()[5].bounds.y, cfg.invaderStartY + cfg.invaderSpacingY);
    EXPECT_EQ(pointsForRow(0), 30);
    EXPECT_EQ(pointsForRow(1), 20);
    EXPECT_EQ(pointsForRow(2), 10);
    EXPECT_EQ(pointsForRow(7), 10);
}

TEST(Formation, MovesRightThenDropsAndReversesAtEachWall) {
    GameConfig cfg = defaultCfg();
    InvaderFormation f(cfg);
    const float x0 = f.invaders()[0].bounds.x;
    f.step();
    EXPECT_FLOAT_EQ(f.invaders()[0].bounds.x, x0 + cfg.invaderStepX);
    EXPECT_EQ(f.direction(), 1);

    f.translate(kRightEdgeShift - cfg.invaderStepX, 0.f);     // right edge now exactly at wall
    const float y0 = f.invaders()[0].bounds.y, x1 = f.invaders()[0].bounds.x;
    f.step();                                                  // next move would leave world
    EXPECT_FLOAT_EQ(f.invaders()[0].bounds.y, y0 + cfg.invaderDropY);
    EXPECT_FLOAT_EQ(f.invaders()[0].bounds.x, x1);             // no sideways move on a drop step
    EXPECT_EQ(f.direction(), -1);

    f.step();                                                  // now heads left
    EXPECT_FLOAT_EQ(f.invaders()[0].bounds.x, x1 - cfg.invaderStepX);

    f.translate(-f.invaders()[0].bounds.x, 0.f);               // left edge at wall
    const float y1 = f.invaders()[0].bounds.y;
    f.step();
    EXPECT_FLOAT_EQ(f.invaders()[0].bounds.y, y1 + cfg.invaderDropY);
    EXPECT_EQ(f.direction(), 1);
}

TEST(Formation, WallBoundaryAndRemovedEdgeColumn) {
    GameConfig cfg = defaultCfg();
    InvaderFormation f(cfg);
    f.translate(kRightEdgeShift - cfg.invaderStepX, 0.f);      // right edge at 790
    f.step();                                                  // lands exactly on 800: allowed
    EXPECT_EQ(f.direction(), 1);
    EXPECT_FLOAT_EQ(f.invaders()[4].bounds.x + cfg.invaderWidth, cfg.worldWidth);

    InvaderFormation g(cfg);
    for (int r = 0; r < cfg.invaderRows; ++r) g.kill(static_cast<std::size_t>(r * cfg.invaderCols + 4));
    g.translate(kRightEdgeShift, 0.f);                         // old edge at wall, real edge 60px short
    g.step();
    EXPECT_EQ(g.direction(), 1);                               // keeps going: no drop
}

TEST(Formation, KillSemanticsAndEmptyFormation) {
    InvaderFormation f(defaultCfg());
    EXPECT_TRUE(f.kill(0));
    EXPECT_FALSE(f.kill(0));                                   // already dead
    EXPECT_FALSE(f.kill(999));                                 // out of range
    EXPECT_EQ(f.aliveCount(), 14);
    for (std::size_t i = 0; i < f.invaders().size(); ++i) f.kill(i);
    EXPECT_TRUE(f.allDead());
    const float x0 = f.invaders()[0].bounds.x;
    f.step();                                                  // nothing alive: no movement
    EXPECT_FLOAT_EQ(f.invaders()[0].bounds.x, x0);
    EXPECT_EQ(f.direction(), 1);
}

TEST(Formation, LowestBottomTracksOnlyAliveInvaders) {
    GameConfig cfg = defaultCfg();
    InvaderFormation f(cfg);
    EXPECT_FLOAT_EQ(f.lowestBottom(), cfg.invaderStartY + 2 * cfg.invaderSpacingY + cfg.invaderHeight);
    for (int c = 0; c < cfg.invaderCols; ++c) f.kill(static_cast<std::size_t>(2 * cfg.invaderCols + c));
    EXPECT_FLOAT_EQ(f.lowestBottom(), cfg.invaderStartY + cfg.invaderSpacingY + cfg.invaderHeight);
    for (std::size_t i = 0; i < f.invaders().size(); ++i) f.kill(i);
    EXPECT_FLOAT_EQ(f.lowestBottom(), -1.f);
}

TEST(Formation, LowestAliveInColumn) {
    GameConfig cfg = defaultCfg();
    InvaderFormation f(cfg);
    EXPECT_EQ(f.lowestAliveInColumn(2), 2 * cfg.invaderCols + 2);
    f.kill(static_cast<std::size_t>(2 * cfg.invaderCols + 2));
    EXPECT_EQ(f.lowestAliveInColumn(2), 1 * cfg.invaderCols + 2);
    for (int r = 0; r < cfg.invaderRows; ++r) f.kill(static_cast<std::size_t>(r * cfg.invaderCols + 3));
    EXPECT_EQ(f.lowestAliveInColumn(3), -1);                   // empty column
    EXPECT_EQ(f.lowestAliveInColumn(99), -1);                  // invalid column
}
