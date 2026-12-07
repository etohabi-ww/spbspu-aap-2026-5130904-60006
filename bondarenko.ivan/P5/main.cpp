#include "../common/complexquad.hpp"
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace bondarenko
{
  const int FATAL_ERROR = 1;
  constexpr double RECT_WIDTH = 4.0;
  constexpr double RECT_HEIGHT = 2.0;
  constexpr double POLYGON_RADIUS = 2.0;
  constexpr std::size_t POLYGON_COUNT = 3;
  constexpr int PRECISION = 6;
  constexpr double POLYGON_CENTER_X = 5.0;
  namespace
  {
    constexpr double HALF = 0.5;
    void scaleShapes(Shape *const *shapes, std::size_t count,
                     const point_t &point, double coefficient)
    {
      if (!std::isfinite(point.x) || !std::isfinite(point.y) ||
          !std::isfinite(coefficient) || coefficient <= 0.0)
      {
        throw std::invalid_argument("invalid scaling argument");
      }

      for (std::size_t i = 0; i < count; ++i)
      {
        Shape &shape = *shapes[i];

        const point_t before = shape.getFrameRect().pos;

        shape.move(point);

        const point_t after = shape.getFrameRect().pos;

        shape.scale(coefficient);

        shape.move((before.x - after.x) * coefficient,
                   (before.y - after.y) * coefficient);
      }
    }

    rectangle_t getTotalFrameRect(Shape *const *shapes, std::size_t count)
    {
      if (count == 0)
      {
        throw std::invalid_argument("no shapes");
      }

      const rectangle_t first = shapes[0]->getFrameRect();

      double left = first.pos.x - first.width * HALF;

      double right = first.pos.x + first.width * HALF;

      double bottom = first.pos.y - first.height * HALF;

      double top = first.pos.y + first.height * HALF;

      for (std::size_t i = 1; i < count; ++i)
      {
        const rectangle_t rect = shapes[i]->getFrameRect();

        left = std::min(left, rect.pos.x - rect.width * HALF);

        right = std::max(right, rect.pos.x + rect.width * HALF);

        bottom = std::min(bottom, rect.pos.y - rect.height * HALF);

        top = std::max(top, rect.pos.y + rect.height * HALF);
      }

      return {right - left,
              top - bottom,
              {left + (right - left) * HALF, bottom + (top - bottom) * HALF}};
    }

    void printFrameRect(const rectangle_t &rect)
    {
      std::cout << "width=" << rect.width << " height=" << rect.height
                << " center=(" << rect.pos.x << ", " << rect.pos.y << ")";
    }

    void printShapes(Shape *const *shapes, std::size_t count)
    {
      double total_area = 0.0;

      for (std::size_t i = 0; i < count; ++i)
      {
        const double area = shapes[i]->getArea();

        total_area += area;

        std::cout << "Shape " << i + 1 << ": area=" << area << "; ";

        printFrameRect(shapes[i]->getFrameRect());

        std::cout << "\n";
      }

      std::cout << "Total area: " << total_area << "\n";

      std::cout << "Total Frame: ";

      printFrameRect(getTotalFrameRect(shapes, count));

      std::cout << "\n";
    }
  } // namespace
} // namespace bondarenko

int main()
{
  using namespace bondarenko;

  try
  {
    Rectangle rectangle(RECT_WIDTH, RECT_HEIGHT, {POLYGON_RADIUS, 1.0});

    Regular regular({POLYGON_CENTER_X, 0.0}, POLYGON_RADIUS, POLYGON_COUNT);

    Complexquad quad({0.0, 0.0}, {RECT_WIDTH, RECT_WIDTH}, {0.0, RECT_WIDTH},
                     {RECT_HEIGHT, 0.0});

    Shape *shapes[] = {&rectangle, &regular, &quad};

    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << std::fixed << std::setprecision(PRECISION);

    std::cout << "Before scaling:\n";

    printShapes(shapes, count);

    point_t point{};
    double coefficient = 0.0;

    if (!(std::cin >> point.x >> point.y >> coefficient) ||
        !std::isfinite(point.x) || !std::isfinite(point.y) ||
        !std::isfinite(coefficient) || coefficient <= 0.0)
    {
      throw std::invalid_argument("wrong arguments");
    }

    scaleShapes(shapes, count, point, coefficient);

    std::cout << "After scaling:\n";

    printShapes(shapes, count);
  }
  catch (const std::exception &error)
  {
    std::cerr << error.what() << "\n";

    return FATAL_ERROR;
  }

  return 0;
}
