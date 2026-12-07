#include "regular.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace bondarenko
{
  namespace
  {
    const double PI = std::acos(-1.0);
    const double FULL_ANGLE = PI + PI;
    constexpr double HALF = 0.5;
  } // namespace

  Regular::Regular(const point_t &pos, double radius, std::size_t count)
      : pos_(pos), radius_(radius), count_(count)
  {
    if (!std::isfinite(radius_) || radius_ <= 0.0 || count_ < 3 ||
        !std::isfinite(pos_.x) || !std::isfinite(pos_.y))
    {
      throw std::invalid_argument("Invalid polygon");
    }
  }

  point_t Regular::getVertex(std::size_t index) const
  {
    const double angle = FULL_ANGLE * PI * index / count_;

    return {pos_.x + radius_ * std::cos(angle),
            pos_.y + radius_ * std::sin(angle)};
  }

  double Regular::getArea() const
  {
    return HALF * count_ * radius_ * radius_ *
           std::sin(FULL_ANGLE * PI / count_);
  }

  rectangle_t Regular::getFrameRect() const
  {
    const point_t first = getVertex(0);

    double min_x = first.x;
    double max_x = first.x;
    double min_y = first.y;
    double max_y = first.y;

    for (std::size_t i = 1; i < count_; ++i)
    {
      const point_t vertex = getVertex(i);

      min_x = std::min(min_x, vertex.x);
      max_x = std::max(max_x, vertex.x);

      min_y = std::min(min_y, vertex.y);
      max_y = std::max(max_y, vertex.y);
    }

    return {max_x - min_x,
            max_y - min_y,
            {min_x + (max_x - min_x) * HALF, min_y + (max_y - min_y) * HALF}};
  }

  void Regular::move(const point_t &pos) { pos_ = pos; }

  void Regular::move(double dx, double dy) { move({pos_.x + dx, pos_.y + dy}); }

  void Regular::scale(double coefficient)
  {
    if (!std::isfinite(coefficient) || coefficient <= 0.0)
    {
      throw std::invalid_argument("invalid coefficient");
    }

    radius_ *= coefficient;
  }
} // namespace bondarenko
