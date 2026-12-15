#pragma once
#include <cstddef>
#include <vector>
#include "invaders/Config.h"
#include "invaders/Rect.h"

namespace si {

struct Invader {
    Rect bounds;
    int  row   = 0;
    int  col   = 0;
    int  points = 0;
    bool alive = true;
};

// Points by row: top row 30, second row 20, everything below 10.
int pointsForRow(int row);

class InvaderFormation {
public:
    explicit InvaderFormation(const GameConfig& cfg = GameConfig{});

    // One formation move: sideways, or drop + reverse if the next move would leave the world.
    void step();

    // Shift every invader (alive or dead) by (dx, dy). Also useful as a test seam.
    void translate(float dx, float dy);

    // Returns true only if the invader existed AND was alive.
    bool kill(std::size_t index);

    int   aliveCount() const;
    bool  allDead()    const { return aliveCount() == 0; }
    int   direction()  const { return dir_; }          // +1 right, -1 left
    float lowestBottom() const;                         // largest y+h of an alive invader, -1 if none

    // Index of the lowest alive invader in a column, or -1.
    int lowestAliveInColumn(int col) const;

    const std::vector<Invader>& invaders() const { return invaders_; }
    int rows() const { return cfg_.invaderRows; }
    int cols() const { return cfg_.invaderCols; }

private:
    GameConfig cfg_;
    std::vector<Invader> invaders_;
    int dir_ = 1;
};

}
