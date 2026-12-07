#ifndef REGULAR_HPP
#define REGULAR_HPP

#include "shape.hpp"
#include <cstddef>

namespace bondarenko
{
  class Regular : public Shape
  {
  public:
    Regular(const point_t &pos, double radius, std::size_t count);

    double getArea() const override;

    rectangle_t getFrameRect() const override;

    void move(const point_t &pos) override;

    void move(double dx, double dy) override;

    void scale(double coefficient) override;

  private:
    point_t pos_;
    double radius_;
    std::size_t count_;

    point_t getVertex(std::size_t index) const;
  };
} // namespace bondarenko

#endif
