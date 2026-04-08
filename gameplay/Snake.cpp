#include "Snake.h"

Snake::Snake(int startX, int startY)
    : head_(nullptr), tail_(nullptr), direction_(Direction::Stop), pendingGrowth_(0)
{
    Reset(startX, startY);
}

Snake::~Snake()
{
    Clear();
}

void Snake::Reset(int startX, int startY)
{
    Clear();
    direction_ = Direction::Stop;
    pendingGrowth_ = 0;

    Node* node = new Node{{startX, startY}, nullptr};
    head_ = node;
    tail_ = node;
}

void Snake::LoadState(const std::vector<Point>& segments, Direction dir, int pendingGrowth)
{
    Clear();
    direction_ = dir;
    pendingGrowth_ = pendingGrowth;

    if (segments.empty()) return;

    for (auto it = segments.rbegin(); it != segments.rend(); ++it)
    {
        PushFront(*it);
    }
}

void Snake::SetDirection(Direction dir)
{
    direction_ = dir;
}

Direction Snake::GetDirection() const
{
    return direction_;
}

void Snake::Move()
{
    if (head_ == nullptr || direction_ == Direction::Stop)
    {
        return;
    }

    Point next = head_->point;
    switch (direction_)
    {
    case Direction::Left:
        next.x--;
        break;
    case Direction::Right:
        next.x++;
        break;
    case Direction::Up:
        next.y--;
        break;
    case Direction::Down:
        next.y++;
        break;
    case Direction::Stop:
        break;
    }

    PushFront(next);
    if (pendingGrowth_ > 0)
    {
        pendingGrowth_--;
    }
    else
    {
        PopBack();
    }
}

void Snake::Grow()
{
    pendingGrowth_++;
}

Point Snake::Head() const
{
    return head_ ? head_->point : Point{0, 0};
}

bool Snake::SelfCollision() const
{
    if (head_ == nullptr)
    {
        return false;
    }

    Point headPoint = head_->point;
    for (Node* cur = head_->next; cur != nullptr; cur = cur->next)
    {
        if (cur->point.x == headPoint.x && cur->point.y == headPoint.y)
        {
            return true;
        }
    }
    return false;
}

bool Snake::Occupies(int x, int y) const
{
    for (Node* cur = head_; cur != nullptr; cur = cur->next)
    {
        if (cur->point.x == x && cur->point.y == y)
        {
            return true;
        }
    }
    return false;
}

std::vector<Point> Snake::GetSegments() const
{
    std::vector<Point> segments;
    for (Node* cur = head_; cur != nullptr; cur = cur->next)
    {
        segments.push_back(cur->point);
    }
    return segments;
}

void Snake::Clear()
{
    while (head_ != nullptr)
    {
        Node* temp = head_;
        head_ = head_->next;
        delete temp;
    }
    tail_ = nullptr;
}

void Snake::PushFront(const Point& point)
{
    Node* node = new Node{point, head_};
    head_ = node;
    if (tail_ == nullptr)
    {
        tail_ = node;
    }
}

void Snake::PopBack()
{
    if (head_ == nullptr)
    {
        return;
    }

    if (head_ == tail_)
    {
        delete tail_;
        head_ = nullptr;
        tail_ = nullptr;
        return;
    }

    Node* prev = head_;
    while (prev->next != tail_)
    {
        prev = prev->next;
    }

    delete tail_;
    tail_ = prev;
    tail_->next = nullptr;
}
