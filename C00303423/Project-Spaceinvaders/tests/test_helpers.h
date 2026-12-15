#pragma once
#include <gtest/gtest.h>
#include <memory>
#include "invaders/Game.h"

namespace testutil {

using namespace si;

// Small deterministic world: formation moves every tick, no extra lives by default.
inline GameConfig defaultCfg() {
    GameConfig c;
    c.extraLifeEvery = 0;
    return c;
}

// Drive helpers used by the FSM tests
inline void killAllInvaders(Game& g) {
    for (std::size_t i = 0; i < g.formation().invaders().size(); ++i) g.formation().kill(i);
}

inline void forceWin(Game& g)  { killAllInvaders(g); g.update(); }

inline void forceLose(Game& g) {
    while (g.player().isAlive()) g.player().loseLife();
    g.update();
}

// A player bullet placed directly on top of invader `index` (so one update() hits it).
inline Bullet bulletOn(const Game& g, std::size_t index) {
    const Rect b = g.formation().invaders()[index].bounds;
    return Bullet(Rect{b.x + b.w / 2.f - 2.f, b.y + b.h / 2.f, 4.f, 4.f}, 0.f, true);
}

}  // namespace testutil
