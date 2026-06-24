#pragma once
#include "Global.h"
#include "Exceptions.h"

// Holds data for a single high score entry
struct ScoreEntry
{
    char playerName[50];
    int score;
    int timeSeconds;

    ScoreEntry();
    ScoreEntry(const char* name, int s, int t);
};

// Manages loading, saving, and sorting the top 50 scores
class ScoreManager
{
private:
    ScoreEntry scores[50];
    int scoreCount;
    string filename;

    void sortScores();

public:
    ScoreManager(string fname);
    void loadScores();
    void saveScores();
    void addScore(const char* name, int score, int time);
    int getScoreCount() const;
    ScoreEntry getScore(int index) const;
};