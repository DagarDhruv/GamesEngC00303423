#pragma once
#include "invaders/Config.h"
#include "invaders/Rect.h"

namespace si {

class Player {
public:
    explicit Player(const GameConfig& cfg = GameConfig{});

    void moveLeft();
    void moveRight();

    void loseLife();     // never goes below 0
    void addLife();
    void reset();

    bool  isAlive() const { return lives_ > 0; }
    int   lives()   const { return lives_; }
    float x()       const { return x_; }
    Rect  bounds()  const { return Rect{x_, y_, cfg_.playerWidth, cfg_.playerHeight}; }

private:
    float startX() const;

    GameConfig cfg_;
    float x_;
    float y_;
    int   lives_;
};

}
