#include "invaders/Game.h"
#include <algorithm>

namespace si {

Game::Game(GameConfig cfg)
    : cfg_(cfg), player_(cfg), formation_(cfg), nextExtraLifeAt_(cfg.extraLifeEvery) {}

void Game::movePlayerLeft() {
    if (state_ != GameState::Playing) return;
    player_.moveLeft();
}

void Game::movePlayerRight() {
    if (state_ != GameState::Playing) return;
    player_.moveRight();
}

int Game::activePlayerBullets() const {
    return static_cast<int>(std::count_if(bullets_.begin(), bullets_.end(),
        [](const Bullet& b) { return b.active() && b.fromPlayer(); }));
}

int Game::activeEnemyBullets() const {
    return static_cast<int>(std::count_if(bullets_.begin(), bullets_.end(),
        [](const Bullet& b) { return b.active() && !b.fromPlayer(); }));
}

bool Game::firePlayer() {
    if (state_ != GameState::Playing) return false;
    if (activePlayerBullets() > 0)    return false;   // classic rule: one shot at a time

    const Rect p = player_.bounds();
    Rect r{p.x + p.w / 2.f - cfg_.bulletWidth / 2.f,
           p.y - cfg_.bulletHeight,
           cfg_.bulletWidth, cfg_.bulletHeight};
    bullets_.emplace_back(r, -cfg_.playerBulletSpeed, true);
    return true;
}

bool Game::enemyFire(int col) {
    if (state_ != GameState::Playing) return false;
    if (col < 0 || col >= formation_.cols()) return false;
    if (activeEnemyBullets() >= cfg_.maxEnemyBullets) return false;

    const int idx = formation_.lowestAliveInColumn(col);
    if (idx < 0) return false;

    const Rect b = formation_.invaders()[static_cast<std::size_t>(idx)].bounds;
    Rect r{b.x + b.w / 2.f - cfg_.bulletWidth / 2.f,
           b.y + b.h,
           cfg_.bulletWidth, cfg_.bulletHeight};
    bullets_.emplace_back(r, cfg_.enemyBulletSpeed, false);
    return true;
}

void Game::update() {
    if (state_ != GameState::Playing) return;

    for (auto& b : bullets_) b.update(cfg_.worldHeight);

    resolveCollisions();

    ++tick_;
    if (cfg_.invaderMoveInterval <= 1 || tick_ % cfg_.invaderMoveInterval == 0) {
        formation_.step();
    }

    evaluateEndConditions();

    bullets_.erase(std::remove_if(bullets_.begin(), bullets_.end(),
                                  [](const Bullet& b) { return !b.active(); }),
                   bullets_.end());
}

void Game::resolveCollisions() {
    for (auto& b : bullets_) {
        if (!b.active()) continue;

        if (b.fromPlayer()) {
            const auto& invs = formation_.invaders();
            for (std::size_t i = 0; i < invs.size(); ++i) {
                if (!invs[i].alive) continue;
                if (b.bounds().intersects(invs[i].bounds)) {
                    const int pts = invs[i].points;
                    formation_.kill(i);
                    awardPoints(pts);
                    b.deactivate();      // a bullet kills at most one invader
                    break;
                }
            }
        } else if (b.bounds().intersects(player_.bounds())) {
            player_.loseLife();
            b.deactivate();
        }
    }
}

void Game::awardPoints(int points) {
    score_ += points;
    if (cfg_.extraLifeEvery > 0) {
        while (score_ >= nextExtraLifeAt_) {
            player_.addLife();
            nextExtraLifeAt_ += cfg_.extraLifeEvery;
        }
    }
}

void Game::evaluateEndConditions() {
    // GameOver has priority over Won if both happen on the same tick.
    if (!player_.isAlive() ||
        formation_.lowestBottom() >= player_.bounds().y) {
        state_ = GameState::GameOver;
    } else if (formation_.allDead()) {
        state_ = GameState::Won;
    }
}

bool Game::pause() {
    if (state_ != GameState::Playing) return false;
    state_ = GameState::Paused;
    return true;
}

bool Game::resume() {
    if (state_ != GameState::Paused) return false;
    state_ = GameState::Playing;
    return true;
}

bool Game::restart() {
    if (state_ != GameState::Won && state_ != GameState::GameOver) return false;
    resetWorld();
    state_ = GameState::Playing;
    return true;
}

void Game::resetWorld() {
    player_ = Player(cfg_);
    formation_ = InvaderFormation(cfg_);
    bullets_.clear();
    score_ = 0;
    nextExtraLifeAt_ = cfg_.extraLifeEvery;
    tick_ = 0;
}

}
