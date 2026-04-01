#include "Game.h"

#include <windows.h>

Game::Game()
    : snake_(kBoardWidth / 2, kBoardHeight / 2),
      food_(kBoardWidth, kBoardHeight),
      renderer_(kBoardWidth, kBoardHeight),
      saveSystem_("save.dat"),
      score_(0),
      highScore_(0),
      isGameOver_(false),
      running_(true)
{
}

int Game::Run()
{
    renderer_.Initialize();
    highScore_ = saveSystem_.LoadHighScore();
    SaveData savedData;
    bool hasSavedData = saveSystem_.LoadGame(savedData);

    while (running_)
    {
        if (hasSavedData)
        {
            snake_.LoadState(savedData.segments, savedData.direction, 0);
            food_.SetPosition(savedData.food.x, savedData.food.y);
            score_ = savedData.score;
            isGameOver_ = false;
            hasSavedData = false;
        }
        else
        {
            StartRound();
        }

        while (!isGameOver_)
        {
            renderer_.DrawFrame(snake_, food_, score_, highScore_);

            InputEvent event = Input::PollInGame();
            if (event.toggleMode)
            {
                renderer_.ToggleWideMode();
            }
            if (event.quitRound)
            {
                isGameOver_ = true;
            }
            if (event.direction != Direction::Stop)
            {
                HandleDirectionChange(event.direction);
            }

            Update();
            Sleep(kFrameDelayMs);
        }

        renderer_.DrawFrame(snake_, food_, score_, highScore_);
        renderer_.DrawGameOverOverlay();

        bool waitChoice = true;
        while (waitChoice)
        {
            InputEvent event = Input::PollGameOver();
            if (event.toggleMode)
            {
                renderer_.ToggleWideMode();
                renderer_.DrawFrame(snake_, food_, score_, highScore_);
                renderer_.DrawGameOverOverlay();
            }
            else if (event.restart)
            {
                waitChoice = false;
            }
            else if (event.exitGame)
            {
                waitChoice = false;
                running_ = false;
            }
        }
    }

    renderer_.Shutdown();
    return 0;
}

void Game::StartRound()
{
    snake_.Reset(kBoardWidth / 2, kBoardHeight / 2);
    food_.Respawn(snake_);
    score_ = 0;
    isGameOver_ = false;
}

void Game::Update()
{
    snake_.Move();

    if (snake_.GetDirection() == Direction::Stop)
    {
        return;
    }

    Point head = snake_.Head();
    if (head.x < 0 || head.x >= kBoardWidth || head.y < 0 || head.y >= kBoardHeight)
    {
        isGameOver_ = true;
        return;
    }

    Point foodPos = food_.Position();
    if (head.x == foodPos.x && head.y == foodPos.y)
    {
        score_ += 10;
        snake_.Grow();
        food_.Respawn(snake_);

        if (score_ > highScore_)
        {
            highScore_ = score_;
            saveSystem_.SaveHighScore(highScore_);
        }
    }

    if (snake_.SelfCollision())
    {
        isGameOver_ = true;
        return;
    }

    SaveData data;
    data.score = score_;
    data.direction = snake_.GetDirection();
    data.food = food_.Position();
    data.segments = snake_.GetSegments();
    saveSystem_.SaveGame(data);
}

void Game::HandleDirectionChange(Direction newDirection)
{
    Direction current = snake_.GetDirection();
    if (IsOpposite(current, newDirection))
    {
        return;
    }
    snake_.SetDirection(newDirection);
}

bool Game::IsOpposite(Direction current, Direction next) const
{
    if (current == Direction::Left && next == Direction::Right)
    {
        return true;
    }
    if (current == Direction::Right && next == Direction::Left)
    {
        return true;
    }
    if (current == Direction::Up && next == Direction::Down)
    {
        return true;
    }
    if (current == Direction::Down && next == Direction::Up)
    {
        return true;
    }
    return false;
}
