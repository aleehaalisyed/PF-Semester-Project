

#include "util.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

// -------- constants --------
const int N = 20;            // board is 20x20
const int CELL = 36;         // pixel size of one cell
const int BX = 20;           // board left pixel
const int BY = 60;           // board bottom pixel
const int TOTAL_ROADS = 260; // 65% roads, 35% buildings
const int TOTAL_BUILDINGS = 140;
const int GAME_TICKS = 3600; // 3600 * 50ms = 180 seconds
const int MAXPASS = 8;       // passenger slots
const int MAXCARS = 30;

// board cell types
// 0 = road, 1 = building, 2 = tree, 3 = box
int board[N][N];

// list of road cells (used when making the random board)
int roadR[TOTAL_ROADS];
int roadC[TOTAL_ROADS];
int roadCount = 0;

struct Car {
  int r, c;
  int dr, dc;    // direction
  int col;       // color index from carColors
  int moveCount; // ticks since last move
};

struct Passenger {
  int r, c;     // pickup position
  int dr, dc;   // destination
  bool waiting; // true if still waiting on the board
  bool active;  // slot in use or not
};

// pointers for dynamic arrays (required concept)
Car *cars = NULL;
Passenger *pass = NULL;
int carCount = 0;
int carriedIndex = -1; // index of passenger in taxi, -1 if none

// game states
const int MENU = 0;
const int BOARDVIEW = 1;
const int COLOR = 2;
const int NAME = 3;
const int PLAY = 4;
const int OVER = 5;
int state = MENU;

// taxi and player
int taxiR = 0;
int taxiC = 0;
int taxiColor = 0; // 0 = red, 1 = yellow
string playerName = "";
int score = 0;
int dropped = 0;
int tick = 0;
int timeLeft = GAME_TICKS;
int lastTaxiTick = -100;
int pendingR = 0, pendingC = 0;
bool autoMode = false;
int autoR = 0, autoC = 0;
int autoDelay = 0;
int autoWait = 0;

// speeds
int carDelay = 8;  // ticks for car to move one cell
int taxiDelay = 5; // red starts slower
int overtakeCool = 0;

// leaderboard arrays (size 5)
string hsNames[5];
int hsScores[5];
int hsCount = 0;

// colors for other cars (not red and not yellow)
int carColors[] = {ROYAL_BLUE,  PURPLE,     DARK_CYAN, HOT_PINK,
                   DARK_ORCHID, SLATE_BLUE, CHOCOLATE, STEEL_BLUE};

// debug counter, left in from testing
int totalMoves = 0;

// -------- function prototypes --------
void genBoard();
int countReachable();
void placeObstacles();
void initGame();
void spawnPassenger();
int countWaiting();
int carAt(int r, int c);
int waitingPassengerAt(int r, int c);
bool canWalkCell(int r, int c);
void tryMovePlayer(int dr, int dc);
void checkOvertake(int dr, int dc);
bool pickupPassenger();
void dropPassenger();
void addCar();
void moveCars();
bool canCarGo(int r, int c, int self);
int findAutoStep(int &sr, int &sc);
void loadLeaderboard();
void saveLeaderboard();
void sortLeaderboard();
void updateLeaderboard(string pname, int sc);
void endGame();
void cleanup();
void drawBoard();
void drawPassenger(int r, int c);
void drawTaxi();
void drawCar(Car *c);
void drawHUD();
void drawTom(int cx, int cy);
void drawJerry(int cx, int cy);

int cellX(int c) { return BX + c * CELL; }
int cellY(int r) { return BY + (N - 1 - r) * CELL; }

// -------- board generation (bonus: 35% buildings, all corners reachable)
// --------
void genBoard() {
  int r, c, i, tries;
  bool ok = false;
  int attempt = 0;

  // try again if we can not place all buildings without blocking roads
  while (!ok && attempt < 100) {
    attempt++;
    for (r = 0; r < N; r++)
      for (c = 0; c < N; c++)
        board[r][c] = 0; // start with all roads

    int placed = 0;
    tries = 0;
    while (placed < TOTAL_BUILDINGS && tries < 5000) {
      tries++;
      r = rand() % N;
      c = rand() % N;
      if (board[r][c] == 1)
        continue;
      if (r == 0 && c == 0)
        continue; // taxi start must be road
      // keep the four corners as road so they are always reachable
      if ((r == 0 || r == N - 1) && (c == 0 || c == N - 1))
        continue;

      board[r][c] = 1;
      // check that all remaining roads are still connected
      if (countReachable() != (N * N - placed - 1)) {
        board[r][c] = 0; // undo, this building blocked the road
      } else {
        placed++;
      }
    }
    if (placed == TOTAL_BUILDINGS)
      ok = true;
  }

  // fill the road list (used for random placement)
  roadCount = 0;
  for (r = 0; r < N; r++) {
    for (c = 0; c < N; c++) {
      if (board[r][c] == 0) {
        roadR[roadCount] = r;
        roadC[roadCount] = c;
        roadCount++;
      }
    }
  }
  cout << "board made in " << attempt << " tries, roads = " << roadCount
       << endl;
}

// count road cells you can reach from taxi start, avoiding obstacles
int countReachable() {
  bool vis[N][N];
  int qR[400], qC[400];
  int r, c, head = 0, tail = 0;
  for (r = 0; r < N; r++)
    for (c = 0; c < N; c++)
      vis[r][c] = false;
  qR[tail] = 0;
  qC[tail] = 0;
  tail++;
  vis[0][0] = true;
  int cnt = 0;
  while (head < tail) {
    r = qR[head];
    c = qC[head];
    head++;
    cnt++;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    for (int d = 0; d < 4; d++) {
      int nr = r + dr[d], nc = c + dc[d];
      if (nr < 0 || nr >= N || nc < 0 || nc >= N)
        continue;
      if (vis[nr][nc])
        continue;
      if (board[nr][nc] != 0)
        continue;
      vis[nr][nc] = true;
      qR[tail] = nr;
      qC[tail] = nc;
      tail++;
    }
  }
  return cnt;
}

void placeObstacles() {
  int placed = 0;
  int tries = 0;
  // put 8 obstacles (trees and boxes) on road cells
  while (placed < 8 && tries < 500) {
    tries++;
    int r = rand() % N;
    int c = rand() % N;
    if (board[r][c] != 0)
      continue;
    if (r == 0 && c == 0)
      continue; // taxi start
    if ((r == 0 || r == 19) && (c == 0 || c == 19))
      continue; // keep corners free
    int type = 2 + rand() % 2;
    board[r][c] = type;
    // make sure the board is still fully reachable
    if (countReachable() != roadCount - placed - 1) {
      board[r][c] = 0; // undo if it blocks the roads
    } else {
      placed++;
    }
  }
}

// -------- helper checks --------
int carAt(int r, int c) {
  for (int i = 0; i < carCount; i++) {
    if (cars[i].r == r && cars[i].c == c)
      return i;
  }
  return -1;
}

int waitingPassengerAt(int r, int c) {
  for (int i = 0; i < MAXPASS; i++) {
    if (pass[i].active && pass[i].waiting && pass[i].r == r && pass[i].c == c)
      return i;
  }
  return -1;
}

int countWaiting() {
  int n = 0;
  for (int i = 0; i < MAXPASS; i++)
    if (pass[i].active && pass[i].waiting)
      n++;
  return n;
}

bool canWalkCell(int r, int c) {
  if (r < 0 || r >= N || c < 0 || c >= N)
    return false;
  if (board[r][c] != 0)
    return false;
  if (carAt(r, c) != -1)
    return false;
  if (waitingPassengerAt(r, c) != -1)
    return false;
  return true;
}

// -------- game setup --------
void spawnPassenger() {
  int slot = -1;
  for (int i = 0; i < MAXPASS; i++) {
    if (!pass[i].active) {
      slot = i;
      break;
    }
  }
  if (slot == -1)
    return;

  int tries = 0;
  while (tries < 1000) {
    tries++;
    int r = rand() % N;
    int c = rand() % N;
    if (board[r][c] != 0)
      continue;
    if (r == taxiR && c == taxiC)
      continue;
    if (carAt(r, c) != -1)
      continue;
    if (waitingPassengerAt(r, c) != -1)
      continue;
    pass[slot].r = r;
    pass[slot].c = c;
    pass[slot].dr = 0;
    pass[slot].dc = 0;
    pass[slot].waiting = true;
    pass[slot].active = true;
    return;
  }
}

void addCar() {
  if (carCount >= MAXCARS)
    return;
  int tries = 0;
  while (tries < 1000) {
    tries++;
    int r = rand() % N;
    int c = rand() % N;
    if (board[r][c] != 0)
      continue;
    if (r == taxiR && c == taxiC)
      continue;
    if (carAt(r, c) != -1)
      continue;
    if (waitingPassengerAt(r, c) != -1)
      continue;
    Car *nc = &cars[carCount];
    nc->r = r;
    nc->c = c;
    int d = rand() % 4;
    if (d == 0) {
      nc->dr = -1;
      nc->dc = 0;
    } else if (d == 1) {
      nc->dr = 1;
      nc->dc = 0;
    } else if (d == 2) {
      nc->dr = 0;
      nc->dc = -1;
    } else {
      nc->dr = 0;
      nc->dc = 1;
    }
    nc->col = carColors[rand() % 8];
    nc->moveCount = 0;
    carCount++;
    return;
  }
}

void initGame() {
  cout << "starting new game, " << playerName << endl;
  genBoard();
  placeObstacles();

  taxiR = 0;
  taxiC = 0;
  score = 0;
  dropped = 0;
  tick = 0;
  timeLeft = GAME_TICKS;
  lastTaxiTick = -100;
  pendingR = 0;
  pendingC = 0;
  carriedIndex = -1;
  autoMode = false;
  autoWait = 0;
  overtakeCool = 0;
  totalMoves = 0;

  // taxi speed: yellow is faster than red
  if (taxiColor == 1)
    taxiDelay = 3;
  else
    taxiDelay = 5;

  carDelay = 8;

  if (cars != NULL) {
    delete[] cars;
    cars = NULL;
  }
  if (pass != NULL) {
    delete[] pass;
    pass = NULL;
  }
  cars = new Car[MAXCARS];
  pass = new Passenger[MAXPASS];
  carCount = 0;

  for (int i = 0; i < MAXPASS; i++) {
    pass[i].active = false;
    pass[i].waiting = false;
    pass[i].r = 0;
    pass[i].c = 0;
    pass[i].dr = 0;
    pass[i].dc = 0;
  }

  for (int i = 0; i < 5; i++)
    addCar();
  for (int i = 0; i < 4; i++)
    spawnPassenger();
}
