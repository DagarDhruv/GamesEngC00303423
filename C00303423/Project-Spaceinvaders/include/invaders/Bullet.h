#pragma once
#include "invaders/Rect.h"

namespace si {

class Bullet {
public:
    // vy < 0 travels up (player bullet), vy > 0 travels down (enemy bullet).
    Bullet(Rect bounds, float vy, bool fromPlayer);

    void update(float worldHeight);   // moves, deactivates once fully off-screen
    void deactivate() { active_ = false; }

    bool active()     const { return active_; }
    bool fromPlayer() const { return fromPlayer_; }
    Rect bounds()     const { return bounds_; }

private:
    Rect  bounds_;
    float vy_;
    bool  fromPlayer_;
    bool  active_ = true;
};

}
