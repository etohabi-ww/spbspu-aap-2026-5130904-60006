#include "complexquad.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace bondarenko
{
  namespace
  {
    constexpr double HALF = 0.5;
    point_t substract(const point_t &a, const point_t &b)
    {
      return {a.x - b.x, a.y - b.y};
    }

    double cross(const point_t &a, const point_t &b)
    {
      return a.x * b.y - a.y * b.x;
    }

    bool findIntersection(const point_t &a, const point_t &b, const point_t &c,
                          const point_t &d, point_t &intersection)
    {
      const point_t r = substract(b, a);
      const point_t s = substract(d, c);
      const point_t ca = substract(c, a);

      const double denominator = cross(r, s);

      if (denominator == 0.0 || !std::isfinite(denominator))
      {
        return false;
      }

      const double t = cross(ca, s) / denominator;

      const double u = cross(ca, r) / denominator;

      if (!(t > 0.0 && t < 1.0 && u > 0.0 && u < 1.0))
      {
        return false;
      }

      intersection = {a.x + t * r.x, a.y + t * r.y};

      return std::isfinite(intersection.x) && std::isfinite(intersection.y);
    }

    double triangleArea(const point_t &a, const point_t &b, const point_t &c)
    {
      return std::abs(cross(substract(b, a), substract(c, a))) * HALF;
    }
  } // namespace

  Complexquad::Complexquad(const point_t &a, const point_t &b, const point_t &c,
                           const point_t &d)
      : vertices_{a, b, c, d}, center_{}
  {
    for (const point_t &vertex : vertices_)
    {
      if (!std::isfinite(vertex.x) || !std::isfinite(vertex.y))
      {
        throw std::invalid_argument("invalid vertex");
      }
    }

    if (!findIntersection(a, b, c, d, center_))
    {
      if (!findIntersection(b, c, d, a, center_))
      {
        throw std::invalid_argument("complexquad doesnt have intersections");
      }

      vertices_[0] = b;
      vertices_[1] = c;
      vertices_[2] = d;
      vertices_[3] = a;
    }
  }

  double Complexquad::getArea() const
  {
    return triangleArea(center_, vertices_[1], vertices_[2]) +
           triangleArea(center_, vertices_[3], vertices_[0]);
  }

  rectangle_t Complexquad::getFrameRect() const
  {
    double min_x = vertices_[0].x;
    double max_x = vertices_[0].x;
    double min_Y = vertices_[0].y;
    double max_y = vertices_[0].y;

    for (const point_t &vertex : vertices_)
    {
      min_x = std::min(min_x, vertex.x);
      max_x = std::max(max_x, vertex.x);

      min_Y = std::min(min_Y, vertex.y);
      max_y = std::max(max_y, vertex.y);
    }

    return {max_x - min_x,
            max_y - min_Y,
            {min_x + (max_x - min_x) * HALF, min_Y + (max_y - min_Y) * HALF}};
  }

  void Complexquad::move(const point_t &pos)
  {
    move(pos.x - center_.x, pos.y - center_.y);
  }

  void Complexquad::move(double dx, double dy)
  {
    for (point_t &vertex : vertices_)
    {
      vertex.x += dx;
      vertex.y += dy;
    }

    center_.x += dx;
    center_.y += dy;
  }

  void Complexquad::scale(double coefficient)
  {
    if (!std::isfinite(coefficient) || coefficient <= 0.0)
    {
      throw std::invalid_argument("invalid coefficient");
    }

    for (point_t &vertex : vertices_)
    {
      vertex.x = center_.x + (vertex.x - center_.x) * coefficient;

      vertex.y = center_.y + (vertex.y - center_.y) * coefficient;
    }
  }
} // namespace bondarenko
