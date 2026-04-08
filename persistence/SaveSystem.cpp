#include "persistence/SaveSystem.h"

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
    SaveData existing;
    const bool hasGameState = LoadGame(existing);

    std::ofstream out(fileName_, std::ios::trunc);
    if (!out)
    {
        return;
    }

    out << score << '\n';
    if (hasGameState)
    {
        out << existing.score << ' '
            << static_cast<int>(existing.direction) << ' '
            << existing.food.x << ' '
            << existing.food.y << ' '
            << existing.segments.size() << '\n';

        for (const Point& p : existing.segments)
        {
            out << p.x << ' ' << p.y << '\n';
        }
    }
}

bool SaveSystem::LoadGame(SaveData& data) const
{
    std::ifstream in(fileName_);
    if (!in)
    {
        return false;
    }

    int highScore = 0;
    int directionValue = 0;
    int foodX = 0;
    int foodY = 0;
    std::size_t segmentCount = 0;

    if (!(in >> highScore))
    {
        return false;
    }

    if (!(in >> data.score >> directionValue >> foodX >> foodY >> segmentCount))
    {
        return false;
    }

    if (segmentCount == 0)
    {
        return false;
    }

    if (directionValue < static_cast<int>(Direction::Stop) || directionValue > static_cast<int>(Direction::Down))
    {
        return false;
    }

    data.direction = static_cast<Direction>(directionValue);
    data.food = {foodX, foodY};
    data.segments.clear();
    data.segments.reserve(segmentCount);

    for (std::size_t i = 0; i < segmentCount; ++i)
    {
        Point p{};
        if (!(in >> p.x >> p.y))
        {
            return false;
        }
        data.segments.push_back(p);
    }

    return true;
}

void SaveSystem::SaveGame(const SaveData& data) const
{
    int highScore = LoadHighScore();
    std::ofstream out(fileName_, std::ios::trunc);
    if (!out)
    {
        return;
    }

    out << highScore << '\n';
    out << data.score << ' '
        << static_cast<int>(data.direction) << ' '
        << data.food.x << ' '
        << data.food.y << ' '
        << data.segments.size() << '\n';

    for (const Point& p : data.segments)
    {
        out << p.x << ' ' << p.y << '\n';
    }
}
