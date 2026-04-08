#pragma once

#include <vector>

struct Point
{
    int x;
    int y;
};

enum class Direction
{
    Stop = 0,
    Left,
    Right,
    Up,
    Down
};

class Snake
{
public:
    Snake(int startX, int startY);
    ~Snake();

    void Reset(int startX, int startY);
    void LoadState(const std::vector<Point>& segments, Direction dir, int pendingGrowth);
    void SetDirection(Direction dir);
    Direction GetDirection() const;

    void Move();
    void Grow();

    Point Head() const;
    bool SelfCollision() const;
    bool Occupies(int x, int y) const;
    std::vector<Point> GetSegments() const;

private:
    struct Node
    {
        Point point;
        Node* next;
    };

    Node* head_;
    Node* tail_;
    Direction direction_;
    int pendingGrowth_;

    void Clear();
    void PushFront(const Point& point);
    void PopBack();
};
