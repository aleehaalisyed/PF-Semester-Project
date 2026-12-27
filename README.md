# Rush Hour — PF Semester Project (CS07)

A single-player **Rush Hour** taxi game built in **C++** with **OpenGL / FreeGLUT** for the Programming Fundamentals (CS07) Fall 2026 semester project at the Institute of Space Technology, Islamabad.

Pick up **Jerry**, avoid **Tom** (obstacles) and moving traffic, drop Jerry off at the **green destination cell**, and score **100+ points in 3 minutes** to win!

---

## Project Structure

| File | Description |
|---|---|
| `task1_setup.h` | Constants, `Car` & `Passenger` structs, dynamic arrays/pointers, game state variables, function prototypes, random 20×20 board generation (35% buildings / 65% roads with full reachability), obstacle/car/passenger spawning, and `initGame()`. |
| `task2_gameplay.h` | Taxi movement, collision penalties, overtake bonus, passenger pickup & drop-off, continuous traffic movement, and AUTO mode shortest-path BFS. |
| `task3_leaderboard_drawing.h` | Top-5 leaderboard file handling (`highscores.txt`), cleanup, and OpenGL drawing functions (board, Tom, Jerry, taxi, cars, HUD). |
| `tak4-screen-and-control.cpp` | `GameDisplay()`, keyboard/mouse callbacks, timer loop, and `main()` tying all task headers together. |
| `pf-theory.cpp` | Complete single-file version of the game. |
| `util.h` / `util.cpp` / `CImg.h` | Starter graphics helper library (OpenGL / GLUT). |
| `Makefile` / `install-libraries.sh` | Build configuration and library setup script. |
| `highscores.txt` | Persistent top-5 leaderboard file (auto-created if missing). |

---

## Features

- **Start Menu:** Start Game, view top-5 Leader Board (`highscores.txt`), or Exit.
- **Taxi Selection & Name Entry:** Choose **Yellow** (faster, higher obstacle penalty), **Red** (slower, lower obstacle penalty), or **Random**, then enter your player name.
- **Random 20×20 Board (Bonus):** Generates a new board every game with 35% buildings and 65% roads, keeping all corners reachable.
- **Dynamic Traffic & Passengers:**
  - Always keeps 3–5 waiting passengers on the board.
  - Other cars use non-red, non-yellow colors and move continuously.
  - Every 2 successful drops adds 1 car and increases traffic speed.
- **Scoring & Win Condition:**
  - `+10` points per successful drop-off
  - `+1` point for overtaking another car
  - `-5` points for hitting a passenger
  - Red Taxi: `-2` obstacle (Tom) / `-3` other car
  - Yellow Taxi: `-4` obstacle (Tom) / `-2` other car
  - **3-minute timer** — score **100 or more** to win!
- **AUTO Mode (Bonus):** Toggle automatic navigation using BFS shortest-path routing that avoids obstacles and cars.

---

## Controls

| Key | Action |
|---|---|
| `1` / `2` / `3` | Start Game / Leader Board / Exit (Main Menu) |
| `Y` / `R` / `A` | Select Yellow / Red / Random Taxi |
| `Enter` | Confirm name / Return to menu |
| `←` `→` `↑` `↓` | Move taxi |
| `Space` | Pick up / Drop off Jerry |
| `A` | Toggle AUTO mode on / off (during gameplay) |
| `ESC` | Return to menu (or exit from menu) |

---

## How to Build & Run

### Linux / WSL (using provided Makefile)
```bash
bash install-libraries.sh
make
./game
```

### Windows (MSYS2 UCRT64 with FreeGLUT)
```powershell
g++ pf-theory.cpp -o game.exe -lfreeglut -lopengl32 -lglu32
.\game.exe
```

Or compile the modular version:
```powershell
g++ tak4-screen-and-control.cpp -o game.exe -lfreeglut -lopengl32 -lglu32
.\game.exe
```

---

## Concepts Used

- Functions and modular header organization
- Pointers and dynamic memory allocation (`new` / `delete[]`)
- Structs and 2D arrays
- File handling (`ifstream` / `ofstream` for `highscores.txt`)
- Breadth-First Search (BFS) for board connectivity and AUTO mode pathfinding
- Event-driven OpenGL / FreeGLUT rendering and input callbacks

---

## Author

- **Course:** Programming Fundamentals (CS07) — Fall 2026
- **Institution:** Institute of Space Technology, Islamabad
- **GitHub:** [aleehaalisyed/PF-Semester-Project](https://github.com/aleehaalisyed/PF-Semester-Project)
