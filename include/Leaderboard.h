
#pragma once

#include <string>
#include <vector>

struct LeaderboardEntry {
    int rank = 0;
    std::string name;
    int score = 0;
};

namespace Leaderboard {


inline const char* ServerUrl() { return ""; }


void UpdateNameInput();


std::string PlayerName();


void ClearNameInput();


void DrawNameInput(int x, int y);


void SubmitScore(const std::string& playerName, int score);

void FetchTop10();

bool IsLoaded();
const std::vector<LeaderboardEntry>& Entries();

void Draw(int x, int y);

}  
