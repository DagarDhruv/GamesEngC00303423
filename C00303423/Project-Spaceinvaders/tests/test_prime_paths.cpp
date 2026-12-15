// Prime path coverage of the game FSM.
//   P=Playing  Pa=Paused  W=Won  G=GameOver
//   edges: P->Pa, Pa->P, P->W, P->G, W->P, G->P      => 12 prime paths
// Each case starts a fresh game in Playing, applies a sequence of events and checks the exact
// trace of states visited. Every trace CONTAINS the prime path it targets.
#include "test_helpers.h"
#include <vector>
using namespace testutil;

namespace {

enum class Ev { Pause, Resume, Win, Lose, Restart };

void apply(Game& g, Ev e) {
    switch (e) {
        case Ev::Pause:   g.pause();    break;
        case Ev::Resume:  g.resume();   break;
        case Ev::Win:     forceWin(g);  break;
        case Ev::Lose:    forceLose(g); break;
        case Ev::Restart: g.restart();  break;
    }
}

struct PrimePathCase {
    const char*            id;
    const char*            primePath;
    std::vector<Ev>        events;
    std::vector<GameState> trace;   // state after each event
};

using S = GameState;
using E = Ev;

}  // namespace

TEST(PrimePaths, AllTwelvePrimePathsOfTheFsm) {
    const std::vector<PrimePathCase> cases = {
        {"PP01", "[P,Pa,P]",  {E::Pause, E::Resume},                {S::Paused, S::Playing}},
        {"PP02", "[Pa,P,Pa]", {E::Pause, E::Resume, E::Pause},      {S::Paused, S::Playing, S::Paused}},
        {"PP03", "[P,W,P]",   {E::Win, E::Restart},                 {S::Won, S::Playing}},
        {"PP04", "[W,P,W]",   {E::Win, E::Restart, E::Win},         {S::Won, S::Playing, S::Won}},
        {"PP05", "[P,G,P]",   {E::Lose, E::Restart},                {S::GameOver, S::Playing}},
        {"PP06", "[G,P,G]",   {E::Lose, E::Restart, E::Lose},       {S::GameOver, S::Playing, S::GameOver}},
        {"PP07", "[Pa,P,W]",  {E::Pause, E::Resume, E::Win},        {S::Paused, S::Playing, S::Won}},
        {"PP08", "[Pa,P,G]",  {E::Pause, E::Resume, E::Lose},       {S::Paused, S::Playing, S::GameOver}},
        {"PP09", "[W,P,Pa]",  {E::Win, E::Restart, E::Pause},       {S::Won, S::Playing, S::Paused}},
        {"PP10", "[W,P,G]",   {E::Win, E::Restart, E::Lose},        {S::Won, S::Playing, S::GameOver}},
        {"PP11", "[G,P,Pa]",  {E::Lose, E::Restart, E::Pause},      {S::GameOver, S::Playing, S::Paused}},
        {"PP12", "[G,P,W]",   {E::Lose, E::Restart, E::Win},        {S::GameOver, S::Playing, S::Won}},
    };
    ASSERT_EQ(cases.size(), 12u);

    for (const auto& c : cases) {
        SCOPED_TRACE(std::string(c.id) + " " + c.primePath);
        Game g(defaultCfg());
        ASSERT_EQ(g.state(), S::Playing);
        ASSERT_EQ(c.events.size(), c.trace.size());
        for (std::size_t i = 0; i < c.events.size(); ++i) {
            apply(g, c.events[i]);
            EXPECT_EQ(g.state(), c.trace[i]) << "at event #" << i;
        }
    }
}
