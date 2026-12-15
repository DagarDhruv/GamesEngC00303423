#include "invaders/InvaderFormation.h"
#include <algorithm>

namespace si {

int pointsForRow(int row) {
    if (row <= 0) return 30;
    if (row == 1) return 20;
    return 10;
}

InvaderFormation::InvaderFormation(const GameConfig& cfg) : cfg_(cfg) {
    for (int r = 0; r < cfg_.invaderRows; ++r) {
        for (int c = 0; c < cfg_.invaderCols; ++c) {
            Invader inv;
            inv.bounds = Rect{cfg_.invaderStartX + static_cast<float>(c) * cfg_.invaderSpacingX,
                              cfg_.invaderStartY + static_cast<float>(r) * cfg_.invaderSpacingY,
                              cfg_.invaderWidth, cfg_.invaderHeight};
            inv.row = r;
            inv.col = c;
            inv.points = pointsForRow(r);
            invaders_.push_back(inv);
        }
    }
}

void InvaderFormation::translate(float dx, float dy) {
    for (auto& inv : invaders_) {
        inv.bounds.x += dx;
        inv.bounds.y += dy;
    }
}

void InvaderFormation::step() {
    bool any = false;
    float minX = 0.f, maxRight = 0.f;
    for (const auto& inv : invaders_) {
        if (!inv.alive) continue;
        const float right = inv.bounds.x + inv.bounds.w;
        if (!any) {
            minX = inv.bounds.x;
            maxRight = right;
            any = true;
        } else {
            minX = std::min(minX, inv.bounds.x);
            maxRight = std::max(maxRight, right);
        }
    }
    if (!any) {
        return;  // nothing alive, nothing to move
    }

    const float dx = static_cast<float>(dir_) * cfg_.invaderStepX;
    if (minX + dx < 0.f || maxRight + dx > cfg_.worldWidth) {
        translate(0.f, cfg_.invaderDropY);
        dir_ = -dir_;
    } else {
        translate(dx, 0.f);
    }
}

bool InvaderFormation::kill(std::size_t index) {
    if (index >= invaders_.size()) return false;
    if (!invaders_[index].alive)   return false;
    invaders_[index].alive = false;
    return true;
}

int InvaderFormation::aliveCount() const {
    return static_cast<int>(std::count_if(invaders_.begin(), invaders_.end(),
                                          [](const Invader& i) { return i.alive; }));
}

float InvaderFormation::lowestBottom() const {
    float result = -1.f;
    for (const auto& inv : invaders_) {
        if (inv.alive) {
            result = std::max(result, inv.bounds.y + inv.bounds.h);
        }
    }
    return result;
}

int InvaderFormation::lowestAliveInColumn(int col) const {
    int best = -1;
    for (std::size_t i = 0; i < invaders_.size(); ++i) {
        const auto& inv = invaders_[i];
        if (inv.alive && inv.col == col) {
            if (best < 0 || inv.row > invaders_[static_cast<std::size_t>(best)].row) {
                best = static_cast<int>(i);
            }
        }
    }
    return best;
}

}
