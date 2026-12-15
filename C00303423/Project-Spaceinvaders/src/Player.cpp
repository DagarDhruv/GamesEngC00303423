#include "invaders/Player.h"

namespace si {

Player::Player(const GameConfig& cfg)
    : cfg_(cfg),
      x_(startX()),
      y_(cfg.worldHeight - cfg.playerHeight - 10.f),
      lives_(cfg.playerLives) {}

float Player::startX() const {
    return (cfg_.worldWidth - cfg_.playerWidth) / 2.f;  // centred
}

void Player::moveLeft() {
    x_ -= cfg_.playerSpeed;
    if (x_ < 0.f) {
        x_ = 0.f;
    }
}

void Player::moveRight() {
    x_ += cfg_.playerSpeed;
    const float maxX = cfg_.worldWidth - cfg_.playerWidth;
    if (x_ > maxX) {
        x_ = maxX;
    }
}

void Player::loseLife() {
    if (lives_ > 0) {
        --lives_;
    }
}

void Player::addLife() { ++lives_; }

void Player::reset() {
    x_ = startX();
    lives_ = cfg_.playerLives;
}

}
