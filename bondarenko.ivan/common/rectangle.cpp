#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>

namespace bondarenko
{
  Rectangle::Rectangle(double width, double height, const point_t& pos) : width_(width), height_(height), pos_(pos)
  {
    if (!std::isfinite(width_) || !std::isfinite(height_) || width_ <= 0.0 || height_ <= 0.0 || !std::isfinite(pos_.x)
      || !std::isfinite(pos_.y))
    {
      throw std::invalid_argument("invalid rectangle");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, pos_};
  }

  void Rectangle::move(double dx, double dy)
  {
    move({pos_.x + dx, pos_.y + dy});
  }

  void Rectangle::move(const point_t& pos)
  {
    pos_ = pos;
  }

  void Rectangle::scale(double coefficient)
  {
    if (!std::isfinite(coefficient) || coefficient <= 0.0)
    {
      throw std::invalid_argument("invalid coefficient");
    }
    width_ *= coefficient;
    height_ *= coefficient;
  }
} // namespace bondarenko
