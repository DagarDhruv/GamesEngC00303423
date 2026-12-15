#pragma once
#include <vector>
#include "invaders/Bullet.h"
#include "invaders/Config.h"
#include "invaders/InvaderFormation.h"
#include "invaders/Player.h"

namespace si {

// Finite State Machine (see docs/TEST_PLAN.md for the full diagram)
//
//   Playing --pause()--> Paused --resume()--> Playing
//   Playing --update(): all invaders dead--------------------> Won
//   Playing --update(): player dead / invaders reach player--> GameOver
//   Won / GameOver --restart()--> Playing
//
enum class GameState { Playing, Paused, Won, GameOver };

class Game {
public:
    explicit Game(GameConfig cfg = GameConfig{});

    void movePlayerLeft();
    void movePlayerRight();
    bool firePlayer();           // false if blocked (wrong state or bullet already in flight)

    bool enemyFire(int col);     // false if not Playing, limit reached, bad column or empty column

    void update();

    bool pause();                // Playing -> Paused
    bool resume();               // Paused  -> Playing
    bool restart();              // Won / GameOver -> Playing (fresh game)

    GameState state() const { return state_; }
    int  score() const { return score_; }
    int  lives() const { return player_.lives(); }
    int  activePlayerBullets() const;
    int  activeEnemyBullets() const;

    const Player&            player()    const { return player_; }
    const InvaderFormation&  formation() const { return formation_; }
    const std::vector<Bullet>& bullets() const { return bullets_; }

    Player&           player()    { return player_; }
    InvaderFormation& formation() { return formation_; }
    void addBullet(const Bullet& b) { bullets_.push_back(b); }

private:
    void resolveCollisions();
    void awardPoints(int points);
    void evaluateEndConditions();
    void resetWorld();

    GameConfig       cfg_;
    Player           player_;
    InvaderFormation formation_;
    std::vector<Bullet> bullets_;
    GameState state_ = GameState::Playing;
    int score_ = 0;
    int nextExtraLifeAt_ = 0;
    int tick_ = 0;
};

}
