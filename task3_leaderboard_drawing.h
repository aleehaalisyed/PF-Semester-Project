// -------- leaderboard file handling --------
void loadLeaderboard() {
    hsCount = 0;
    for (int i = 0; i < 5; i++) {
        hsNames[i] = "";
        hsScores[i] = 0;
    }
    ifstream in("highscores.txt");
    if (!in) {
        // first time, no file yet
        cout << "highscores.txt not found, empty leaderboard" << endl;
        return;
    }
    int s;
    string line;
    while (hsCount < 5 && (in >> s)) {
        getline(in, line);
        // remove spaces at start of name
        int p = 0;
        while (p < (int)line.size() && (line[p] == ' ' || line[p] == '\t' || line[p] == '\r')) p++;
        string nm = line.substr(p);
        if (nm.size() > 0) {
            hsScores[hsCount] = s;
            hsNames[hsCount] = nm;
            hsCount++;
        }
    }
    in.close();
    sortLeaderboard();
}

void sortLeaderboard() {
    // simple bubble sort, highest score first
    for (int i = 0; i < hsCount - 1; i++) {
        for (int j = 0; j < hsCount - 1 - i; j++) {
            if (hsScores[j] < hsScores[j + 1]) {
                int temp = hsScores[j];
                hsScores[j] = hsScores[j + 1];
                hsScores[j + 1] = temp;
                string tn = hsNames[j];
                hsNames[j] = hsNames[j + 1];
                hsNames[j + 1] = tn;
            }
        }
    }
}

void saveLeaderboard() {
    ofstream out("highscores.txt");
    if (!out) {
        cout << "could not open highscores.txt for writing" << endl;
        return;
    }
    for (int i = 0; i < hsCount; i++) {
        out << hsScores[i] << " " << hsNames[i] << endl;
    }
    out.close();
}

void updateLeaderboard(string pname, int sc) {
    if (pname == "") pname = "Player";
    bool qualify = false;
    if (hsCount < 5) {
        hsScores[hsCount] = sc;
        hsNames[hsCount] = pname;
        hsCount++;
        qualify = true;
    } else if (sc > hsScores[4]) {
        // remove lowest (last one) and add new score
        hsScores[4] = sc;
        hsNames[4] = pname;
        qualify = true;
    }
    if (qualify) {
        sortLeaderboard();
        saveLeaderboard();
        cout << "new high score saved!" << endl;
    }
}

void endGame() {
    state = OVER;
    cout << "game over, score = " << score << endl;
    updateLeaderboard(playerName, score);
}

void cleanup() {
    if (cars != NULL) { delete[] cars; cars = NULL; }
    if (pass != NULL) { delete[] pass; pass = NULL; }
}

// -------- drawing --------
void drawTom(int cx, int cy) {
    // Tom the cat, he sits on the road and blocks the taxi
    DrawCircle(cx - 9, cy + 10, 5, colors[DARK_SLATE_GRAY]);   // ears
    DrawCircle(cx + 9, cy + 10, 5, colors[DARK_SLATE_GRAY]);
    DrawCircle(cx - 9, cy + 10, 2, colors[HOT_PINK]);
    DrawCircle(cx + 9, cy + 10, 2, colors[HOT_PINK]);
    DrawCircle(cx, cy + 1, 11, colors[STEEL_BLUE]);            // head
    DrawCircle(cx - 4, cy + 5, 4, colors[WHITE]);              // eyes
    DrawCircle(cx + 4, cy + 5, 4, colors[WHITE]);
    DrawCircle(cx - 4, cy + 5, 2, colors[BLACK]);
    DrawCircle(cx + 4, cy + 5, 2, colors[BLACK]);
    DrawCircle(cx - 5, cy - 4, 5, colors[WHITE]);              // cheeks
    DrawCircle(cx + 5, cy - 4, 5, colors[WHITE]);
    DrawCircle(cx, cy - 2, 3, colors[HOT_PINK]);               // nose
    DrawLine(cx - 13, cy - 2, cx - 5, cy - 3, 1, colors[BLACK]);   // whiskers
    DrawLine(cx + 13, cy - 2, cx + 5, cy - 3, 1, colors[BLACK]);
    DrawLine(cx - 13, cy + 2, cx - 5, cy + 1, 1, colors[BLACK]);
    DrawLine(cx + 13, cy + 2, cx + 5, cy + 1, 1, colors[BLACK]);
}

void drawJerry(int cx, int cy) {
    // Jerry the mouse, this is who the taxi picks up
    DrawCircle(cx - 8, cy + 9, 6, colors[CHOCOLATE]);   // ears
    DrawCircle(cx + 8, cy + 9, 6, colors[CHOCOLATE]);
    DrawCircle(cx - 8, cy + 9, 3, colors[PERU]);
    DrawCircle(cx + 8, cy + 9, 3, colors[PERU]);
    DrawCircle(cx, cy, 9, colors[CHOCOLATE]);           // head
    DrawCircle(cx, cy - 4, 5, colors[PERU]);            // face
    DrawCircle(cx - 3, cy + 2, 3, colors[WHITE]);       // eyes
    DrawCircle(cx + 3, cy + 2, 3, colors[WHITE]);
    DrawCircle(cx - 3, cy + 2, 1, colors[BLACK]);
    DrawCircle(cx + 3, cy + 2, 1, colors[BLACK]);
    DrawCircle(cx, cy - 3, 2, colors[BLACK]);           // nose
    DrawLine(cx - 10, cy - 4, cx - 4, cy - 4, 1, colors[BLACK]);   // whiskers
    DrawLine(cx + 10, cy - 4, cx + 4, cy - 4, 1, colors[BLACK]);
}

void drawPassenger(int r, int c) {
    int cx = cellX(c) + CELL / 2;
    int cy = cellY(r) + CELL / 2;
    drawJerry(cx, cy);
}

void drawBoard() {
    // wooden frame around the board
    DrawRoundRect(BX - 8, BY - 8, N * CELL + 16, N * CELL + 16, colors[SADDLE_BROWN], 10);

    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            int x = cellX(c);
            int y = cellY(r);
            if (board[r][c] == 0) {
                // road: light checker tiles
                if ((r + c) % 2 == 0) DrawSquare(x, y, CELL, colors[WHITE]);
                else DrawSquare(x, y, CELL, colors[MISTY_ROSE]);
                DrawSquare(x + CELL / 2 - 1, y + CELL / 2 - 1, 2, colors[LIGHT_GRAY]);
            } else if (board[r][c] == 1) {
                // cartoon building with lit windows
                float* wall = colors[SLATE_BLUE];
                if ((r + c) % 2 == 0) wall = colors[STEEL_BLUE];
                DrawSquare(x, y, CELL, wall);
                DrawRectangle(x, y + CELL - 6, CELL, 6, colors[DARK_SLATE_GRAY]);
                DrawSquare(x + 5, y + 18, 7, colors[GOLD]);
                DrawSquare(x + 22, y + 18, 7, colors[GOLD]);
                DrawSquare(x + 5, y + 6, 7, colors[LIGHT_CYAN]);
                DrawSquare(x + 22, y + 6, 7, colors[LIGHT_CYAN]);
            } else {
                // road tile with Tom on it (he is the obstacle)
                DrawSquare(x, y, CELL, colors[WHITE]);
                drawTom(x + CELL / 2, y + CELL / 2);
            }
        }
    }

    // highlight destination in green if carrying Jerry
    if (carriedIndex != -1) {
        int r = pass[carriedIndex].dr;
        int c = pass[carriedIndex].dc;
        int x = cellX(c);
        int y = cellY(r);
        DrawSquare(x + 1, y + 1, CELL - 2, colors[LIME_GREEN]);
        DrawSquare(x + 5, y + 5, CELL - 10, colors[GREEN]);
        DrawSquare(x + 13, y + 13, CELL - 26, colors[LIME_GREEN]);
    }
}

void drawTaxi() {
    int x = cellX(taxiC);
    int y = cellY(taxiR);
    float* tc = colors[RED];
    if (taxiColor == 1) tc = colors[YELLOW];
    // shadow
    DrawRoundRect(x + 4, y + 4, 30, 22, colors[LIGHT_GRAY], 6);
    // body
    DrawRoundRect(x + 2, y + 7, 32, 22, tc, 6);
    // roof light
    DrawRoundRect(x + 12, y + 28, 12, 5, colors[GOLD], 2);
    // window
    DrawRectangle(x + 10, y + 19, 16, 7, colors[SKY_BLUE]);
    // checker stripe
    DrawSquare(x + 6, y + 12, 4, colors[BLACK]);
    DrawSquare(x + 14, y + 12, 4, colors[WHITE]);
    DrawSquare(x + 22, y + 12, 4, colors[BLACK]);
    // wheels
    DrawCircle(x + 10, y + 8, 5, colors[BLACK]);
    DrawCircle(x + 26, y + 8, 5, colors[BLACK]);
    DrawCircle(x + 10, y + 8, 2, colors[LIGHT_GRAY]);
    DrawCircle(x + 26, y + 8, 2, colors[LIGHT_GRAY]);

    // "J" tag on top when Jerry is inside the taxi
    if (carriedIndex != -1) {
        DrawString(x + 13, y + 34, "J", colors[GREEN]);
    }
}

void drawCar(Car* c) {
    int x = cellX(c->c);
    int y = cellY(c->r);
    DrawRoundRect(x + 5, y + 5, 28, 20, colors[LIGHT_GRAY], 5);
    DrawRoundRect(x + 3, y + 8, 30, 20, colors[c->col], 5);
    DrawRectangle(x + 11, y + 19, 14, 6, colors[LIGHT_CYAN]);
    DrawCircle(x + 10, y + 9, 4, colors[BLACK]);
    DrawCircle(x + 26, y + 9, 4, colors[BLACK]);
}

void drawHUD() {
    // cartoon panel on the right side
    DrawRoundRect(750, 28, 262, 792, colors[WHITE], 14);
    DrawRoundRect(758, 36, 246, 776, colors[ROYAL_BLUE], 12);
    DrawRoundRect(764, 748, 234, 56, colors[GOLD], 10);
    DrawString(788, 770, "RUSH HOUR", colors[BLACK]);
    int x = 778;
    int y = 720;
    DrawString(x, y, "Name: " + playerName, colors[WHITE]); y -= 28;
    if (taxiColor == 1) DrawString(x, y, "Taxi: Yellow", colors[YELLOW]);
    else DrawString(x, y, "Taxi: Red", colors[HOT_PINK]);
    y -= 28;
    DrawString(x, y, "Score: " + Num2Str(score), colors[GOLD]); y -= 28;
    int secs = (timeLeft * 50) / 1000;
    if (secs < 0) secs = 0;
    int mm = secs / 60;
    int ss = secs % 60;
    string ts = Num2Str(mm) + ":";
    if (ss < 10) ts += "0";
    ts += Num2Str(ss);
    DrawString(x, y, "Time: " + ts, colors[ORANGE]); y -= 28;
    DrawString(x, y, "Saved: " + Num2Str(dropped), colors[LIME_GREEN]); y -= 28;
    DrawString(x, y, "Jerry left: " + Num2Str(countWaiting()), colors[WHITE]); y -= 28;
    DrawString(x, y, "Cars: " + Num2Str(carCount), colors[WHITE]); y -= 28;
    if (autoMode) DrawString(x, y, "Mode: AUTO", colors[AQUA]);
    else DrawString(x, y, "Mode: MANUAL", colors[WHITE]);
    y -= 28;

    if (carriedIndex != -1) {
        DrawString(x, y, "Drop Jerry at GREEN", colors[LIME_GREEN]); y -= 28;
    } else {
        DrawString(x, y, "Pick up Jerry", colors[WHITE]); y -= 28;
    }

    y -= 14;
    DrawString(x, y, "Arrows = move", colors[LIGHT_CYAN]); y -= 24;
    DrawString(x, y, "Space = pick/drop", colors[LIGHT_CYAN]); y -= 24;
    DrawString(x, y, "A = auto on/off", colors[LIGHT_CYAN]); y -= 24;
    DrawString(x, y, "ESC = quit to menu", colors[LIGHT_CYAN]); y -= 24;
}
