#include "regular.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace bondarenko {
  namespace {
    const double PI = std::acos(-1.0);
  }

  Regular::Regular(const point_t& pos, double radius, std::size_t count):
    pos_(pos), radius_(radius), count_(count)
  {
    if(!std::isfinite(radius_) || radius_ <= 0.0 || count_ <= 3 ||
      !std::isfinite(pos_.x) || !std::isfinite(pos_.y))
    {
      throw std::invalid_argument("Invalid polygon");
    }
  }

  point_t Regular::getVertex(std::size_t index) const
  {
    const double angle = 2.0 * PI * index / count_;

    return {
      pos_.x + radius_ * std::cos(angle),
      pos_.y + radius_ * std::sin(angle)
    };
  }

  double Regular::getArea() const
  {
    return 0.5 * count_ * radius_ * radius_ * std::sin(2.0 * PI / count_);
  }

  rectangle_t Regular::getFrameRect() const
  {
    const point_t first = getVertex(0);

    double minX = first.x;
    double maxX = first.x;
    double minY = first.y;
    double maxY = first.y;

    for (std::size_t i = 1; i < count_; ++i)
    {
      const point_t vertex = getVertex(i);

      minX = std::min(minX, vertex.x);
      maxX = std::max(maxX, vertex.x);

      minY = std::min(minY, vertex.y);
      maxY = std::max(maxY, vertex.y);
    }

    return {
      maxX - minX, maxY - minY, {minX + (maxX - minX) / 2.0, minY + (maxY - minY) / 2.0}
    };
  }

  void Regular::move(const point_t& pos)
  {
    pos_ = pos;
  }
  
  void Regular::move(double dx, double dy)
  {
    move({pos_.x + dx, pos_.y + dy});
  }

  void Regular::scale(double coefficient)
  {
    if(!std::isfinite(coefficient) || coefficient <= 0.0)
    {
      throw std::invalid_argument("invalid coefficient");
    }

    radius_ *= coefficient;
  }
}
