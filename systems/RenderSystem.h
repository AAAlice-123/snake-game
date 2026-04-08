#pragma once

#include <windows.h>

#include <string>
#include <vector>

#include "gameplay/Food.h"
#include "gameplay/Snake.h"

class Renderer
{
public:
    Renderer(int boardWidth, int boardHeight);

    void Initialize();
    void Shutdown();

    void ToggleWideMode();
    bool IsWideMode() const;

    void DrawFrame(const Snake& snake,
                   const Food& food,
                   int score,
                   int highScore,
                   int fruitsEaten,
                   const std::wstring& difficultyText);
    void DrawGameOverOverlay();

private:
    struct Cell
    {
        wchar_t ch;
        WORD attr;
    };

    HANDLE console_;
    int boardWidth_;
    int boardHeight_;
    bool wideMode_;
    int screenWidth_;
    int screenHeight_;
    std::vector<Cell> frontBuffer_;
    std::vector<Cell> backBuffer_;

    int CellSpanX() const;
    int BoardRenderWidth() const;
    int PromptStartX() const;
    int IndexOf(int x, int y) const;

    void RebuildBuffers();
    void ClearBackBuffer();
    void SyncBackFromFront();
    void SetCell(int x, int y, wchar_t ch, WORD attr);
    void DrawText(int x, int y, const std::wstring& text, WORD attr);
    void DrawLogicalCell(int logicalX, int logicalY, wchar_t ch, WORD attr);
    void RenderDiff();

    void showScore(int x,
                   int y,
                   int score,
                   int highScore,
                   int fruitsEaten,
                   const std::wstring& difficultyText);
    void Prompt_info(int x, int y);
    void gameOver_info();
};
