#include <gtest/gtest.h>
#include "invaders/Rect.h"
using si::Rect;

TEST(Rect, OverlapContainmentAndSymmetry) {
    EXPECT_TRUE((Rect{0, 0, 10, 10}).intersects(Rect{5, 5, 10, 10}));      // overlap
    EXPECT_TRUE((Rect{0, 0, 100, 100}).intersects(Rect{40, 40, 5, 5}));    // containment
    EXPECT_FALSE((Rect{0, 0, 10, 10}).intersects(Rect{50, 50, 10, 10}));   // disjoint
    Rect a{0, 0, 10, 10}, b{9, 9, 10, 10};
    EXPECT_EQ(a.intersects(b), b.intersects(a));                           // symmetric
}

// Boundary values: edges that only touch are NOT a collision, 1px overlap is.
TEST(Rect, TouchingEdgesAreNotACollision) {
    EXPECT_FALSE((Rect{0, 0, 10, 10}).intersects(Rect{10, 0, 10, 10}));    // right
    EXPECT_FALSE((Rect{10, 0, 10, 10}).intersects(Rect{0, 0, 10, 10}));    // left
    EXPECT_FALSE((Rect{0, 0, 10, 10}).intersects(Rect{0, 10, 10, 10}));    // bottom
    EXPECT_FALSE((Rect{0, 10, 10, 10}).intersects(Rect{0, 0, 10, 10}));    // top
    EXPECT_TRUE((Rect{0, 0, 10, 10}).intersects(Rect{9, 0, 10, 10}));      // 1px overlap
}

TEST(Rect, OverlapOnOneAxisOnlyIsNotACollision) {
    EXPECT_FALSE((Rect{0, 0, 10, 10}).intersects(Rect{5, 20, 10, 10}));    // x only
    EXPECT_FALSE((Rect{0, 0, 10, 10}).intersects(Rect{20, 5, 10, 10}));    // y only
}
