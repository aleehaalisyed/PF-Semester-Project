// ============================================================
//  Name:        <Your Name>
//  Student-ID:  26020xxxx
//  Section:     <Section #>
//
//  Task 1: Leaderboard & File Handling (Implementation)
// ============================================================

#include "task1_leaderboard.h"
#include <fstream>
using namespace std;

void createLeaderboard(string*& names, int*& scores, int* count) {
    names  = new string[MAX_SCORES];
    scores = new int[MAX_SCORES];
    *count = 0;

    for (int i = 0; i < MAX_SCORES; i++) {
        names[i]  = "";
        scores[i] = 0;
    }
}

void deleteLeaderboard(string*& names, int*& scores) {
    delete[] names;
    delete[] scores;
    names  = 0;
    scores = 0;
}

void sortLeaderboard(string* names, int* scores, int count) {
    // Simple nested loop sort: highest score comes first (index 0)
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (scores[j] > scores[i]) {
                int tempScore = scores[i];
                scores[i]     = scores[j];
                scores[j]     = tempScore;

                string tempName = names[i];
                names[i]        = names[j];
                names[j]        = tempName;
            }
        }
    }
}

void loadLeaderboard(string* names, int* scores, int* count) {
    *count = 0;
    ifstream inFile("highscores.txt");

    // If file does not exist yet (first time playing), leave empty
    if (!inFile.is_open()) {
        return;
    }

    // Each entry is stored on two lines:
    //   Line 1: score
    //   Line 2: player name
    int s = 0;
    string n = "";
    while (*count < MAX_SCORES && (inFile >> s)) {
        inFile.ignore(); // skip newline after the number
        getline(inFile, n);
        if (n == "") {
            n = "Player";
        }
        scores[*count] = s;
        names[*count]  = n;
        (*count)++;
    }

    inFile.close();
    sortLeaderboard(names, scores, *count);
}

void saveLeaderboard(string* names, int* scores, int count) {
    ofstream outFile("highscores.txt");
    if (!outFile.is_open()) {
        return;
    }

    for (int i = 0; i < count; i++) {
        outFile << scores[i] << "\n";
        outFile << names[i]  << "\n";
    }
    outFile.close();
}

bool updateLeaderboard(string* names, int* scores, int* count,
                       string playerName, int newScore) {
    if (playerName == "") {
        playerName = "Player";
    }

    // If fewer than 5 scores exist, just add this one
    if (*count < MAX_SCORES) {
        names[*count]  = playerName;
        scores[*count] = newScore;
        (*count)++;
        sortLeaderboard(names, scores, *count);
        saveLeaderboard(names, scores, *count);
        return true;
    }

    // Otherwise check if newScore beats the lowest score (index 4)
    sortLeaderboard(names, scores, *count);
    if (newScore > scores[MAX_SCORES - 1]) {
        names[MAX_SCORES - 1]  = playerName;
        scores[MAX_SCORES - 1] = newScore;
        sortLeaderboard(names, scores, *count);
        saveLeaderboard(names, scores, *count);
        return true;
    }

    return false;
}
