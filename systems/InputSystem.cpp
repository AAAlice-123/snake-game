#include "InputSystem.h"
#include <conio.h>

bool InputSystem::IsOpposite(Direction d1, Direction d2) {
    if (d1 == Direction::Stop || d2 == Direction::Stop) return false;
    if (d1 == Direction::Left && d2 == Direction::Right) return true;
    if (d1 == Direction::Right && d2 == Direction::Left) return true;
    if (d1 == Direction::Up && d2 == Direction::Down) return true;
    if (d1 == Direction::Down && d2 == Direction::Up) return true;
    return false;
}

InputEvent InputSystem::ReadSingleKey(bool isBlocking) {
    InputEvent event;
    if (!isBlocking && !_kbhit()) {
        return event;
    }

    int ch = _getch();
    event.hasInput = true;
    if (ch == 13) {
        event.toggleMode = true;
        return event;
    } else if (ch == 27 || ch == 'p' || ch == 'P') { 
        event.pause = true;
        return event;
    }

    if (ch == 224) {
        ch = _getch();
        switch (ch) {
        case 72: event.direction = Direction::Up; break;
        case 80: event.direction = Direction::Down; break;
        case 75: event.direction = Direction::Left; break;
        case 77: event.direction = Direction::Right; break;
        }
        return event;
    }

    switch (ch) {
    case 'a': case 'A': event.direction = Direction::Left; break;
    case 'd': case 'D': event.direction = Direction::Right; break;
    case 'w': case 'W': event.direction = Direction::Up; break;
    case 's': case 'S': event.direction = Direction::Down; break;
    case 'x': case 'X': event.quitRound = true; break;
    case 'y': case 'Y': event.restart = true; break;
    case 'n': case 'N': event.exitGame = true; break;
    case 'v': case 'V': event.changeSpeed = true; break;
    }

    return event;
}

InputEvent InputSystem::PollRunning(Direction currentDir) {
    InputEvent outEvent;

    Direction nextDirection = currentDir;
    while (_kbhit()) {
        InputEvent e = ReadSingleKey(false);
        if (e.hasInput) outEvent.hasInput = true;
        if (e.toggleMode) outEvent.toggleMode = true;
        if (e.quitRound) outEvent.quitRound = true;
        if (e.pause) outEvent.pause = true;
        if (e.changeSpeed) outEvent.changeSpeed = true;

        // Latest legal input override: validate against direction at frame start.
        if (e.direction != Direction::Stop && !IsOpposite(e.direction, currentDir)) {
            nextDirection = e.direction;
        }
    }

    if (nextDirection != currentDir) {
        outEvent.direction = nextDirection;
    }

    return outEvent;
}

InputEvent InputSystem::PollGameOver() {
    return ReadSingleKey(false);
}

InputEvent InputSystem::PollPaused() {
    return ReadSingleKey(false);
}

InputEvent InputSystem::PollMenu() {
    return ReadSingleKey(false);
}

