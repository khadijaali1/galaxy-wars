#include "../headers/ScoreManager.h"

// Default constructor
ScoreEntry::ScoreEntry()
{
    strcpy_s(playerName, "Unknown");
    score = 0;
    timeSeconds = 0;
}

ScoreEntry::ScoreEntry(const char* name, int s, int t)
{
    strncpy_s(playerName, name, 49);
    playerName[49] = '\0';
    score = s;
    timeSeconds = t;
}

// Sorts the scores array in descending order
void ScoreManager::sortScores()
{
    for (int i = 0; i < scoreCount - 1; i++)
    {
        for (int j = 0; j < scoreCount - i - 1; j++)
        {
            if (scores[j].score < scores[j + 1].score)
            {
                ScoreEntry temp = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = temp;
            }
        }
    }
}

ScoreManager::ScoreManager(string fname) : filename(fname), scoreCount(0)
{
    loadScores();
}

// Loads scores from text file
void ScoreManager::loadScores()
{
    try
    {
        ifstream file(filename.c_str());
        if (!file.is_open())
        {
            scoreCount = 0;
            return;
        }

        scoreCount = 0;
        while (scoreCount < 50 && !file.eof())
        {
            file.getline(scores[scoreCount].playerName, 50, ',');
            if (file.eof()) break;

            file >> scores[scoreCount].score;
            file.ignore(1, ',');
            file >> scores[scoreCount].timeSeconds;
            file.ignore(1000, '\n');

            if (strlen(scores[scoreCount].playerName) > 0)
            {
                scoreCount++;
            }
        }
        file.close();
    }
    catch (...)
    {
        throw FileException("Error loading scores from file");
    }
}

// Saves current scores to text file
void ScoreManager::saveScores()
{
    try
    {
        ofstream file(filename.c_str());
        if (!file.is_open())
        {
            throw FileException("Cannot open file for writing");
        }

        for (int i = 0; i < scoreCount; i++)
        {
            file << scores[i].playerName << ","
                << scores[i].score << ","
                << scores[i].timeSeconds << "\n";
        }
        file.close();
    }
    catch (...)
    {
        throw FileException("Error saving scores to file");
    }
}

// Adds a new score and saves immediately
void ScoreManager::addScore(const char* name, int score, int time)
{
    if (score < 0) throw GameException("Invalid score: cannot be negative");
    if (time < 0) throw GameException("Invalid time: cannot be negative");
    if (name == nullptr || strlen(name) == 0) throw GameException("Invalid name: cannot be empty");

    if (scoreCount < 50)
    {
        scores[scoreCount] = ScoreEntry(name, score, time);
        scoreCount++;
    }
    else if (score > scores[49].score)
    {
        // Replace lowest score if full
        scores[49] = ScoreEntry(name, score, time);
    }
    sortScores();

    try
    {
        saveScores();
    }
    catch (FileException& e)
    {
        cout << "WARNING: " << e.getMessage() << endl;
    }
}

int ScoreManager::getScoreCount() const { return scoreCount; }

ScoreEntry ScoreManager::getScore(int index) const
{
    if (index >= 0 && index < scoreCount)
    {
        return scores[index];
    }
    return ScoreEntry();
}