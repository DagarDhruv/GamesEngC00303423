# Space Invaders Game-Logic Testing with Google Test

use GTest to automate testing of Space Invaders **game logic** (no graphics),
to improve reliability, detect bugs and prevent regressions. A small Raylib front end lets you
play the same logic that is being tested.

* Language / tools: **C++17, Google Test, CMake, Raylib** (game window), gcov/gcovr (coverage)
* Test design: **statement + branch coverage**, **FSM state / transition / prime-path coverage**,
  boundary value analysis, equivalence partitioning
* **40 tests**, 100 % statement coverage of the game logic

## Play the game

```bash
./scripts/run_game.sh
```
or manually:
```bash
cmake -S . -B build-game -DBUILD_GAME=ON
cmake --build build-game --target space_invaders
./build-game/space_invaders          # Windows: build-game\Debug\space_invaders.exe
```
Raylib is downloaded automatically the first time (internet needed).
**Linux only:** install the window/GL libraries first:
`sudo apt install build-essential cmake libgl1-mesa-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev`

| Key | Action |
|-----|--------|
| A / Left, D / Right | move |
| Space | shoot (one bullet at a time) |
| P | pause / resume |
| R or Enter | restart after winning or losing |
| Esc | quit |

## Run the tests

```bash
./scripts/run_tests.sh               # builds without the game, runs all 40 tests
```
or manually:
```bash
cmake -S . -B build -DBUILD_GAME=OFF
cmake --build build
cd build && ctest --output-on-failure        # Windows: ctest -C Debug --output-on-failure
```
Run a subset: `./build/invaders_tests --gtest_filter='Fsm.*'`

Coverage report (needs `pip install gcovr`): `./scripts/coverage.sh` then open `coverage/index.html`.

## Project layout

```
CMakeLists.txt            builds logic library, tests, and (optionally) the game
include/invaders/         headers: Config, Rect, Player, Bullet, InvaderFormation, Game
src/                      game logic (no rendering code at all) <- this is what is tested
game/main.cpp             Raylib front end: input + drawing only, calls the Game API
tests/                    GTest suites (40 tests)
  test_rect.cpp               3   collision geometry + boundary values
  test_player.cpp             4   movement, wall clamping, lives
  test_bullet.cpp             3   bullet motion and off-screen removal
  test_formation.cpp          6   invader grid, wall drop/reverse, kill, lookups
  test_game_actions.cpp       6   input, shooting rules, enemy fire, timing, pause freeze
  test_collisions_scoring.cpp 6   hits, scoring, extra lives, invaders reaching the player
  test_game_state_fsm.cpp     8   state + transition coverage, invalid transitions
  test_prime_paths.cpp        1   all 12 prime paths of the FSM (12 cases inside)
  test_regression.cpp         3   regression tests REG-01 .. REG-07
  test_helpers.h              shared helpers
docs/TEST_PLAN.md         test plan, FSM diagram, prime paths, traceability, coverage results
scripts/                  run_tests.sh, run_game.sh, coverage.sh
```
