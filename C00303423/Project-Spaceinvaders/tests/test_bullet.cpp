#include <gtest/gtest.h>
#include "invaders/Bullet.h"
using namespace si;

TEST(Bullet, PlayerGoesUpEnemyGoesDownXNeverChanges) {
    Bullet up(Rect{123, 100, 4, 12}, -10.f, true);
    Bullet down(Rect{50, 100, 4, 12}, 5.f, false);
    EXPECT_TRUE(up.active());
    EXPECT_TRUE(up.fromPlayer());
    EXPECT_FALSE(down.fromPlayer());
    up.update(600.f);
    down.update(600.f);
    EXPECT_FLOAT_EQ(up.bounds().y, 90.f);
    EXPECT_FLOAT_EQ(down.bounds().y, 105.f);
    EXPECT_FLOAT_EQ(up.bounds().x, 123.f);
}

TEST(Bullet, DeactivatesOnlyOnceFullyOffScreen) {
    Bullet top(Rect{100, 5, 4, 12}, -10.f, true);
    top.update(600.f);                       // bottom edge = 7, still visible
    EXPECT_TRUE(top.active());
    top.update(600.f);                       // bottom edge = -3, gone
    EXPECT_FALSE(top.active());

    Bullet edge(Rect{100, 595, 4, 12}, 5.f, false);
    edge.update(600.f);                      // y == 600 exactly: still active
    EXPECT_TRUE(edge.active());
    edge.update(600.f);                      // y == 605: gone
    EXPECT_FALSE(edge.active());
}

TEST(Bullet, InactiveBulletDoesNotMove) {
    Bullet b(Rect{100, 100, 4, 12}, -10.f, true);
    b.deactivate();
    b.update(600.f);
    EXPECT_FLOAT_EQ(b.bounds().y, 100.f);
    EXPECT_FALSE(b.active());
}
