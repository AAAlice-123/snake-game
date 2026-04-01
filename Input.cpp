#include "Input.h"

#include <conio.h>

InputEvent Input::PollInGame()
{
    InputEvent event;
    if (!_kbhit())
    {
        return event;
    }

    int ch = _getch();
    if (ch == 13)
    {
        event.toggleMode = true;
        return event;
    }

    if (ch == 224)
    {
        ch = _getch();
        switch (ch)
        {
        case 72:
            event.direction = Direction::Up;
            break;
        case 80:
            event.direction = Direction::Down;
            break;
        case 75:
            event.direction = Direction::Left;
            break;
        case 77:
            event.direction = Direction::Right;
            break;
        default:
            break;
        }
        return event;
    }

    switch (ch)
    {
    case 'a':
    case 'A':
        event.direction = Direction::Left;
        break;
    case 'd':
    case 'D':
        event.direction = Direction::Right;
        break;
    case 'w':
    case 'W':
        event.direction = Direction::Up;
        break;
    case 's':
    case 'S':
        event.direction = Direction::Down;
        break;
    case 'x':
    case 'X':
        event.quitRound = true;
        break;
    default:
        break;
    }

    return event;
}

InputEvent Input::PollGameOver()
{
    InputEvent event;
    int ch = _getch();
    if (ch == 13)
    {
        event.toggleMode = true;
        return event;
    }

    if (ch == 'y' || ch == 'Y')
    {
        event.restart = true;
    }
    else if (ch == 'n' || ch == 'N')
    {
        event.exitGame = true;
    }
    return event;
}
