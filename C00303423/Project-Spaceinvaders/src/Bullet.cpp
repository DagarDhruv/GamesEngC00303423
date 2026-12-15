#include "invaders/Bullet.h"

namespace si {

Bullet::Bullet(Rect bounds, float vy, bool fromPlayer)
    : bounds_(bounds), vy_(vy), fromPlayer_(fromPlayer) {}

void Bullet::update(float worldHeight) {
    if (!active_) {
        return;
    }
    bounds_.y += vy_;
    if (bounds_.y + bounds_.h < 0.f || bounds_.y > worldHeight) {
        active_ = false;
    }
}

}
