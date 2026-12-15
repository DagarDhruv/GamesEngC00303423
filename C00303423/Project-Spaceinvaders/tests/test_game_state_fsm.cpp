// State coverage + transition coverage for the game FSM.
//   States:       Playing, Paused, Won, GameOver
//   Transitions:  T1 Playing->Paused    pause()
//                 T2 Paused->Playing    resume()
//                 T3 Playing->Won       all invaders dead (update)
//                 T4 Playing->GameOver  player out of lives (update)
//                 T5 Playing->GameOver  invaders reach the player (update)
//                 T6 Won->Playing       restart()
//                 T7 GameOver->Playing  restart()
//   Every other event/state combination is an INVALID transition and must be rejected.
#include "test_helpers.h"
using namespace testutil;

TEST(Fsm, T1_T2_PauseAndResume) {
    Game g(defaultCfg());
    EXPECT_EQ(g.state(), GameState::Playing);               // initial state
    EXPECT_TRUE(g.pause());                                 // T1
    EXPECT_EQ(g.state(), GameState::Paused);
    EXPECT_TRUE(g.resume());                                // T2
    EXPECT_EQ(g.state(), GameState::Playing);
}

TEST(Fsm, T3_PlayingToWon) {
    Game g(defaultCfg());
    killAllInvaders(g);
    EXPECT_EQ(g.state(), GameState::Playing);               // nothing changes until the next tick
    g.update();
    EXPECT_EQ(g.state(), GameState::Won);
}

TEST(Fsm, T4_T5_PlayingToGameOver) {
    Game a(defaultCfg());                                   // T4: no lives left
    while (a.player().isAlive()) a.player().loseLife();
    a.update();
    EXPECT_EQ(a.state(), GameState::GameOver);

    Game b(defaultCfg());                                   // T5: invaders reach the player
    b.formation().translate(0.f, 1000.f);
    b.update();
    EXPECT_EQ(b.state(), GameState::GameOver);
}

TEST(Fsm, T6_T7_RestartFromWonAndGameOver) {
    Game w(defaultCfg());
    forceWin(w);
    EXPECT_TRUE(w.restart());                               // T6
    EXPECT_EQ(w.state(), GameState::Playing);

    Game l(defaultCfg());
    forceLose(l);
    EXPECT_TRUE(l.restart());                               // T7
    EXPECT_EQ(l.state(), GameState::Playing);
}

TEST(Fsm, InvalidTransitionsAreRejectedAndStateUnchanged) {
    Game g(defaultCfg());
    EXPECT_FALSE(g.resume());                               // Playing --resume--> ?
    EXPECT_FALSE(g.restart());                              // Playing --restart--> ?
    EXPECT_EQ(g.state(), GameState::Playing);

    g.pause();
    EXPECT_FALSE(g.pause());                                // Paused --pause--> ?
    EXPECT_FALSE(g.restart());                              // Paused --restart--> ?
    EXPECT_EQ(g.state(), GameState::Paused);

    Game w(defaultCfg());  forceWin(w);
    EXPECT_FALSE(w.pause());                                // Won --pause--> ?
    EXPECT_FALSE(w.resume());                               // Won --resume--> ?
    EXPECT_EQ(w.state(), GameState::Won);

    Game o(defaultCfg());  forceLose(o);
    EXPECT_FALSE(o.pause());                                // GameOver --pause--> ?
    EXPECT_FALSE(o.resume());                               // GameOver --resume--> ?
    EXPECT_EQ(o.state(), GameState::GameOver);
}

TEST(Fsm, UpdateCannotLeavePausedOrTerminalStates) {
    Game p(defaultCfg());                                   // Paused -> Won is not an edge
    p.pause();
    killAllInvaders(p);
    p.update();
    EXPECT_EQ(p.state(), GameState::Paused);

    Game q(defaultCfg());                                   // Paused -> GameOver is not an edge
    q.pause();
    while (q.player().isAlive()) q.player().loseLife();
    q.update();
    EXPECT_EQ(q.state(), GameState::Paused);

    Game w(defaultCfg());  forceWin(w);                     // Won / GameOver are terminal for update()
    w.update(); w.update();
    EXPECT_EQ(w.state(), GameState::Won);
    Game o(defaultCfg());  forceLose(o);
    o.update(); o.update();
    EXPECT_EQ(o.state(), GameState::GameOver);
}

TEST(Fsm, GuardPriorityAndNoSpuriousTransitions) {
    Game both(defaultCfg());                                // win + lose on same tick: lose wins
    killAllInvaders(both);
    while (both.player().isAlive()) both.player().loseLife();
    both.update();
    EXPECT_EQ(both.state(), GameState::GameOver);

    Game idle(defaultCfg());                                // no guard true: stays Playing
    for (int i = 0; i < 10; ++i) idle.update();
    EXPECT_EQ(idle.state(), GameState::Playing);
}

TEST(Fsm, RestartGivesFreshGameAndPauseKeepsData) {
    GameConfig cfg = defaultCfg();
    Game g(cfg);
    g.addBullet(bulletOn(g, 0));
    g.update();                                             // score 30
    const int score = g.score(), alive = g.formation().aliveCount();
    g.pause(); g.resume();
    EXPECT_EQ(g.score(), score);                            // pause/resume keeps data
    EXPECT_EQ(g.formation().aliveCount(), alive);

    g.firePlayer();
    g.player().loseLife();
    forceLose(g);
    ASSERT_TRUE(g.restart());
    EXPECT_EQ(g.score(), 0);
    EXPECT_EQ(g.lives(), cfg.playerLives);
    EXPECT_EQ(g.formation().aliveCount(), cfg.invaderRows * cfg.invaderCols);
    EXPECT_TRUE(g.bullets().empty());
    EXPECT_FLOAT_EQ(g.player().x(), (cfg.worldWidth - cfg.playerWidth) / 2.f);
    EXPECT_FLOAT_EQ(g.formation().invaders()[0].bounds.x, cfg.invaderStartX);
    EXPECT_TRUE(g.firePlayer());                            // and it is playable
}
