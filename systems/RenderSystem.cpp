#include "RenderSystem.h"
#include <ctime>

namespace
{
constexpr int kMaxCellSpanX = 2;

bool IsWideGlyph(wchar_t ch)
{
    // Common CJK/Fullwidth ranges used by console text.
    return (ch >= 0x1100 && ch <= 0x115F) ||
           (ch >= 0x2E80 && ch <= 0xA4CF) ||
           (ch >= 0xAC00 && ch <= 0xD7A3) ||
           (ch >= 0xF900 && ch <= 0xFAFF) ||
           (ch >= 0xFE10 && ch <= 0xFE6F) ||
           (ch >= 0xFF01 && ch <= 0xFF60) ||
           (ch >= 0xFFE0 && ch <= 0xFFE6);
}
}

Renderer::Renderer(int boardWidth, int boardHeight)
    : console_(INVALID_HANDLE_VALUE),
      boardWidth_(boardWidth),
      boardHeight_(boardHeight),
      wideMode_(false),
      screenWidth_(0),
      screenHeight_(0)
{
}

void Renderer::Initialize()
{
    console_ = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(console_, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(console_, &cursorInfo);

    SetConsoleOutputCP(936); // Set to GBK for Chinese environment
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    RebuildBuffers();
}

void Renderer::Shutdown()
{
    if (console_ == INVALID_HANDLE_VALUE)
    {
        return;
    }

    SetConsoleTextAttribute(console_, 0x07);
    COORD pos = {0, static_cast<SHORT>(screenHeight_)};
    SetConsoleCursorPosition(console_, pos);
}

void Renderer::ToggleWideMode()
{
    wideMode_ = !wideMode_;
    RebuildBuffers();
}

bool Renderer::IsWideMode() const
{
    return wideMode_;
}

void Renderer::DrawFrame(const Snake& snake,
                         const Food& food,
                         int score,
                         int highScore,
                         int fruitsEaten,
                         const std::wstring& difficultyText)
{
    ClearBackBuffer();

    const wchar_t borderCh = wideMode_ ? L'@' : L'#';
    const wchar_t fruitCh = wideMode_ ? L'*' : L'F';
    const wchar_t headCh = L'O';
    const wchar_t bodyCh = L'o';

    std::wstring modeText = wideMode_ ? L"全角模式" : L"半角模式";
    std::wstring title = L"贪吃蛇 Snake  |  " + modeText;
    DrawText(0, 0, title, 0x0E);

    for (int logicalX = 0; logicalX < boardWidth_ + 2; logicalX++)
    {
        DrawLogicalCell(logicalX, 1, borderCh, 0x06);
    }

    for (int y = 0; y < boardHeight_; y++)
    {
        DrawLogicalCell(0, y + 2, borderCh, 0x06);
        for (int logicalX = 0; logicalX < boardWidth_; logicalX++)
        {
            DrawLogicalCell(logicalX + 1, y + 2, L' ', 0x07);
        }
        DrawLogicalCell(boardWidth_ + 1, y + 2, borderCh, 0x06);
    }

    for (int logicalX = 0; logicalX < boardWidth_ + 2; logicalX++)
    {
        DrawLogicalCell(logicalX, boardHeight_ + 2, borderCh, 0x06);
    }

    Point foodPos = food.Position();
    DrawLogicalCell(foodPos.x + 1, foodPos.y + 2, fruitCh, 0x0C);

    std::vector<Point> segments = snake.GetSegments();
    if (!segments.empty())
    {
        DrawLogicalCell(segments[0].x + 1, segments[0].y + 2, headCh, 0x0A);
        for (size_t i = 1; i < segments.size(); i++)
        {
            DrawLogicalCell(segments[i].x + 1, segments[i].y + 2, bodyCh, 0x0A);
        }
    }

    // 更新当前难度显示
    showScore(PromptStartX() - 20, 0, score, highScore, fruitsEaten, difficultyText);
    Prompt_info(PromptStartX() - 20, 1);

    // 刷新屏幕
    RenderDiff();
}

void Renderer::DrawGameOverOverlay()
{
    SyncBackFromFront();
    gameOver_info();
    RenderDiff();
}

int Renderer::CellSpanX() const
{
    return wideMode_ ? 2 : 1;
}

int Renderer::BoardRenderWidth() const
{
    return (boardWidth_ + 2) * CellSpanX();
}

int Renderer::PromptStartX() const
{
    // Keep right-side UI anchored: mode switching changes map glyph width only.
    return (boardWidth_ + 2) * kMaxCellSpanX + 3;
}

int Renderer::IndexOf(int x, int y) const
{
    return y * screenWidth_ + x;
}

void Renderer::RebuildBuffers()
{
    // Ensure wide mode characters are accounted for in buffer size
    screenWidth_ = PromptStartX() + 60; 
    screenHeight_ = (boardHeight_ + 4 > 25) ? (boardHeight_ + 4) : 25;

    frontBuffer_.assign(screenWidth_ * screenHeight_, {L'\0', 0});
    backBuffer_.assign(screenWidth_ * screenHeight_, {L' ', 0x07});

    system("cls");
}

void Renderer::ClearBackBuffer()
{
    for (Cell& cell : backBuffer_)
    {
        cell.ch = L' ';
        cell.attr = 0x07;
    }
}

void Renderer::SyncBackFromFront()
{
    backBuffer_ = frontBuffer_;
}

void Renderer::SetCell(int x, int y, wchar_t ch, WORD attr)
{
    if (x < 0 || x >= screenWidth_ || y < 0 || y >= screenHeight_)
    {
        return;
    }
    backBuffer_[IndexOf(x, y)] = {ch, attr};
}

void Renderer::DrawText(int x, int y, const std::wstring& text, WORD attr)
{
    int drawX = x;
    for (int i = 0; i < static_cast<int>(text.size()); i++)
    {
        wchar_t ch = text[i];
        SetCell(drawX, y, ch, attr);
        if (IsWideGlyph(ch))
        {
            // Reserve trailing cell for full-width glyph to keep the buffer aligned.
            SetCell(drawX + 1, y, L' ', attr);
            drawX += 2;
        }
        else
        {
            drawX += 1;
        }
    }
}

void Renderer::DrawLogicalCell(int logicalX, int logicalY, wchar_t ch, WORD attr)
{
    int renderX = logicalX * CellSpanX();
    SetCell(renderX, logicalY, ch, attr);
    if (CellSpanX() == 2)
    {
        SetCell(renderX + 1, logicalY, L' ', attr);
    }
}

void Renderer::RenderDiff()
{
    DWORD written = 0;
    for (int y = 0; y < screenHeight_; y++)
    {
        int x = 0;
        while (x < screenWidth_)
        {
            int idx = IndexOf(x, y);
            if (frontBuffer_[idx].ch == backBuffer_[idx].ch && frontBuffer_[idx].attr == backBuffer_[idx].attr)
            {
                x++;
                continue;
            }

            int startX = x;
            std::wstring chars;
            std::vector<WORD> attrs;
            while (x < screenWidth_)
            {
                int runIdx = IndexOf(x, y);
                if (frontBuffer_[runIdx].ch == backBuffer_[runIdx].ch && frontBuffer_[runIdx].attr == backBuffer_[runIdx].attr)
                {
                    break;
                }
                chars.push_back(backBuffer_[runIdx].ch);
                attrs.push_back(backBuffer_[runIdx].attr);
                frontBuffer_[runIdx] = backBuffer_[runIdx];
                x++;
            }

            COORD runPos = {static_cast<SHORT>(startX), static_cast<SHORT>(y)};
            WriteConsoleOutputCharacterW(console_, chars.c_str(), static_cast<DWORD>(chars.size()), runPos, &written);
            WriteConsoleOutputAttribute(console_, attrs.data(), static_cast<DWORD>(attrs.size()), runPos, &written);
        }
    }
}

void Renderer::showScore(int x,
                         int y,
                         int score,
                         int highScore,
                         int fruitsEaten,
                         const std::wstring& difficultyText)
{
    const int left = x + 20;
    const int right = screenWidth_ - 1;
    for (int row = y + 17; row <= y + 20; ++row)
    {
        for (int col = left; col <= right; ++col)
        {
            SetCell(col, row, L' ', 0x07); // 清空之前的显示
        }
    }

    // 显示当前难度
    DrawText(x + 20, y + 17, L"● 当前难度：" + difficultyText, 0x0F);
    DrawText(x + 20, y + 18, L"● 已吃水果：" + std::to_wstring(fruitsEaten) + L" 个", 0x0F);
    DrawText(x + 20, y + 19, L"● 当前积分：" + std::to_wstring(score) + L" 分", 0x0F);
    DrawText(x + 20, y + 20, L"● 最高积分：" + std::to_wstring(highScore) + L" 分", 0x0F);
}

void Renderer::Prompt_info(int x, int y)
{
    int initialX = 20;
    int initialY = 0;

    DrawText(x + initialX, y + initialY++, L"■ 游戏说明:", 0x0F);
    DrawText(x + initialX, y + initialY++, L"   A. 蛇身自撞，游戏结束", 0x07);
    DrawText(x + initialX, y + initialY++, L"   B. 撞墙，游戏结束", 0x07);
    initialY++;

    DrawText(x + initialX, y + initialY++, L"■ 操作说明:", 0x0F);
    DrawText(x + initialX, y + initialY++, L"   □ 向左移动: A / ←", 0x0B);
    DrawText(x + initialX, y + initialY++, L"   □ 向右移动: D / →", 0x0B);
    DrawText(x + initialX, y + initialY++, L"   □ 向下移动: S / ↓", 0x0B);
    DrawText(x + initialX, y + initialY++, L"   □ 向上移动: W / ↑", 0x0B);
    DrawText(x + initialX, y + initialY++, L"   □ 开始游戏: 任意按键", 0x0B);
    DrawText(x + initialX, y + initialY++, L"   □ 难度切换: V (低/中/高)", 0x0B);
    DrawText(x + initialX, y + initialY++, L"   □ 暂停/继续: P", 0x0B);
    DrawText(x + initialX, y + initialY++, L"   □ 模式切换: Enter 半角/全角", 0x0E);
    DrawText(x + initialX, y + initialY++, L"   □ 退出游戏: X", 0x0B);
    initialY++;

    DrawText(x + initialX, y + initialY, L"■ AAAlice", 0x0D);
}

void Renderer::gameOver_info()
{
    int panelX = 4;
    int panelY = 8;
    DrawText(panelX, panelY, L"╔════════════════╗", 0x0C);
    DrawText(panelX, panelY + 1, L"║   游戏结束!!   ║", 0xEC);
    DrawText(panelX, panelY + 2, L"║ Y 重新开始     ║", 0x0F);
    DrawText(panelX, panelY + 3, L"║ N 退出游戏     ║", 0x0F);
    DrawText(panelX, panelY + 4, L"╚════════════════╝", 0x0C);
}