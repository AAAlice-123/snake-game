#include "SaveSystem.h"

#include <fstream>

SaveSystem::SaveSystem(std::string fileName)
    : fileName_(std::move(fileName))
{
}

int SaveSystem::LoadHighScore() const
{
    std::ifstream in(fileName_);
    int score = 0;
    if (in >> score)
    {
        return score;
    }
    return 0;
}

void SaveSystem::SaveHighScore(int score) const
{
    std::ofstream out(fileName_, std::ios::trunc);
    out << score;
}
