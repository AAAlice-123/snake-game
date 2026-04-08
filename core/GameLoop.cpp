#include "GameLoop.h"
#include <iostream>

const int kBoardWidth = 20;
const int kBoardHeight = 20;

GameLoop::GameLoop()
    : isRunning(false),
      score(0),
      highScore(0),
    fruitsEaten(0),
      stateMachine(),
      timeSystem(),
      renderer(kBoardWidth, kBoardHeight),
      saveSystem("save.dat"),
      snake(kBoardWidth / 2, kBoardHeight / 2),
    food(kBoardWidth, kBoardHeight),
    lastFrameTime(std::chrono::steady_clock::now())
{
}

void GameLoop::StartRound() {
    snake.Reset(kBoardWidth / 2, kBoardHeight / 2);
    food.Respawn(snake);
    score = 0;
    fruitsEaten = 0;
    timeSystem.SetDifficulty(Difficulty::LOW);
    stateMachine.SetState(GameState::RUNNING);
    timeSystem.ResetTimer();
}

int GameLoop::Run() {
    renderer.Initialize();
    highScore = saveSystem.LoadHighScore();
    snake.Reset(kBoardWidth / 2, kBoardHeight / 2);
    food.Respawn(snake);
    score = 0;
    fruitsEaten = 0;
    stateMachine.SetState(GameState::MENU);
    timeSystem.SetDifficulty(Difficulty::LOW);
    timeSystem.ResetTimer();
    lastFrameTime = std::chrono::steady_clock::now();

    isRunning = true;
    while (isRunning) {
        if (stateMachine.GetCurrentState() == GameState::EXIT) {
            isRunning = false;
            break;
        }
        processInput();
        update();
        render();
    }

    renderer.Shutdown();
    return 0;
}

void GameLoop::processInput() {
    GameState state = stateMachine.GetCurrentState();
    
    switch (state) {
        case GameState::MENU: {
            InputEvent e = InputSystem::PollMenu();
            if (e.toggleMode) renderer.ToggleWideMode();
            if (e.exitGame || e.quitRound) {
                stateMachine.SetState(GameState::EXIT);
                break;
            }
            if (e.hasInput) {
                StartRound();
                if (e.direction != Direction::Stop) {
                    snake.SetDirection(e.direction);
                } else {
                    snake.SetDirection(Direction::Right);
                }
            }
            break;
        }
        case GameState::RUNNING: {
            InputEvent e = InputSystem::PollRunning(snake.GetDirection());
            HandleInputRunning(e);
            break;
        }
        case GameState::PAUSED: {
            InputEvent e = InputSystem::PollPaused();
            if (e.toggleMode) renderer.ToggleWideMode();
            if (e.quitRound) stateMachine.SetState(GameState::GAME_OVER);
            if (e.pause) stateMachine.SetState(GameState::RUNNING);
            break;
        }
        case GameState::GAME_OVER: {
            InputEvent e = InputSystem::PollGameOver();
            if (e.toggleMode) renderer.ToggleWideMode();
            if (e.restart) { StartRound(); }
            if (e.exitGame) { stateMachine.SetState(GameState::EXIT); }
            break;
        }
        case GameState::EXIT:
            break;
        default:
            break;
    }
}

void GameLoop::HandleInputRunning(const InputEvent& event) {
    if (event.toggleMode) renderer.ToggleWideMode();
    if (event.quitRound) stateMachine.SetState(GameState::GAME_OVER);
    if (event.pause) stateMachine.SetState(GameState::PAUSED);

    if (event.direction != Direction::Stop &&
        !InputSystem::IsOpposite(event.direction, snake.GetDirection())) {
        snake.SetDirection(event.direction);
    }
}

void GameLoop::update() {
    auto now = std::chrono::steady_clock::now();
    double deltaMs = std::chrono::duration<double, std::milli>(now - lastFrameTime).count();
    lastFrameTime = now;

    if (stateMachine.GetCurrentState() != GameState::RUNNING) {
        timeSystem.ResetTimer();
        return;
    }

    timeSystem.AddDeltaMs(deltaMs);
    SyncDynamicDifficulty();

    if (timeSystem.ConsumeTick()) {
        snake.Move();

        // 边界碰撞
        Point head = snake.Head();
        if (head.x < 0 || head.x >= kBoardWidth || head.y < 0 || head.y >= kBoardHeight) {
            stateMachine.SetState(GameState::GAME_OVER);
            saveSystem.SaveHighScore(score);
            return;
        }

        // 吃食物
        Point foodPos = food.Position();
        if (head.x == foodPos.x && head.y == foodPos.y) {
            snake.Grow();
            score += 5;
            fruitsEaten++;
            SyncDynamicDifficulty();
            if (score > highScore) {
                highScore = score;
            }
            food.Respawn(snake);
        } else if (snake.SelfCollision()) {
            stateMachine.SetState(GameState::GAME_OVER);
            saveSystem.SaveHighScore(score);
            return;
        }

        // 自动保存
        SaveData data;
        data.score = score;
        data.direction = snake.GetDirection();
        data.food = food.Position();
        data.segments = snake.GetSegments();
        saveSystem.SaveGame(data);
    }
}

void GameLoop::SyncDynamicDifficulty() {
    Difficulty target = Difficulty::LOW;
    if (fruitsEaten >= 10) {
        target = Difficulty::HIGH;
    } else if (fruitsEaten >= 5) {
        target = Difficulty::MEDIUM;
    }
    timeSystem.SetDifficulty(target);
}

void GameLoop::render() {
    GameState state = stateMachine.GetCurrentState();

    if (state == GameState::MENU || state == GameState::RUNNING || state == GameState::PAUSED) {
        renderer.DrawFrame(snake,
                           food,
                           score,
                           highScore,
                           fruitsEaten,
                           CurrentDifficultyText());
    } else if (state == GameState::GAME_OVER) {
        renderer.DrawGameOverOverlay();
    }
}

std::wstring GameLoop::CurrentDifficultyText() const {
    if (fruitsEaten >= 10) {
        return L"高级";
    }
    if (fruitsEaten >= 5) {
        return L"中级";
    }
    return L"低级";
}

std::wstring GameLoop::CurrentStateText() const {
    switch (stateMachine.GetCurrentState()) {
        case GameState::MENU:
            return L"等待开始";
        case GameState::RUNNING:
            return L"进行中";
        case GameState::PAUSED:
            return L"已暂停";
        case GameState::GAME_OVER:
            return L"游戏结束";
        case GameState::EXIT:
            return L"退出";
        default:
            return L"未知";
    }
}
