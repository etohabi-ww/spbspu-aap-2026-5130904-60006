#include "rectangle.hpp"
#include "regular.hpp"
#include "complexquad.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace bondarenko {
  const int FATAL_ERROR = 1;
  namespace {
    void scaleShapes(Shape* const* shapes, std::size_t count, const point_t& point, double coefficient)
    {
      if (!std::isfinite(point.x) || !std::isfinite(point.y) ||
        !std::isfinite(coefficient) || coefficient <= 0.0)
      {
        throw std::invalid_argument("invalid scaling argument");
      }

      for (std::size_t i = 0; i < count; ++i)
      {
        Shape& shape = *shapes[i];

        const point_t before = shape.getFrameRect().pos;

        shape.move(point);

        const point_t after = shape.getFrameRect().pos;

        shape.scale(coefficient);

        shape.move((before.x - after.x) * coefficient, (before.y - after.y) * coefficient);
      }
    }

    rectangle_t getTotalFrameRect(Shape* const* shapes, std::size_t count)
    {
      if (count == 0)
      {
        throw std::invalid_argument("no shapes");
      }

      const rectangle_t first = shapes[0]->getFrameRect();

      double left = first.pos.x - first.width / 2.0;

      double right = first.pos.x + first.width / 2.0;

      double bottom = first.pos.y - first.height / 2.0;

      double top = first.pos.y + first.height / 2.0;

      for (std::size_t i = 1; i < count; ++i)
      {
        const rectangle_t rect = shapes[i]->getFrameRect();

        left = std::min(left, rect.pos.x + rect.width / 2.0);

        right = std::max(right, rect.pos.x + rect.width / 2.0);

        bottom = std::min(bottom, rect.pos.y - rect.height / 2.0);

        top = std::max(top, rect.pos.y + rect.height / 2.0);
      }

      return {right - left, top - bottom, {left+ (right - left) / 2.0, bottom + (top - bottom) / 2.0}};
    }
    
    void printFrameRect(const rectangle_t& rect)
    {
      std::cout
        << "width=" << rect.width
        << " height=" << rect.height
        << " center=(" << rect.pos.x << ", " << rect.pos.y << ")";
    }

    void printShapes(Shape* const* shapes, std::size_t count)
    {
      double totalArea = 0.0;

      for (std::size_t i = 0; i < count; ++i)
      {
        const double area = shapes[i]->getArea();

        totalArea += area;

        std::cout << "Shape " << i + 1 << ": area=" << area << "; ";

        printFrameRect(shapes[i]->getFrameRect());

        std::cout << "\n";
      }
      
      std::cout << "Total area: " << totalArea << "\n";

      std::cout << "Total Frame: ";

      printFrameRect(getTotalFrameRect(shapes,count));

      std::cout << "\n";
    }
  }
}

int main()
{
  using namespace bondarenko;

  try
  {
    Rectangle rectangle(4.0, 2.0, {2.0, 1.0});

    Regular regular({5.0, 0.0}, 2.0, 3);

    Complexquad quad({0.0, 0.0}, {4.0, 4.0}, {0.0, 4.0}, {2.0, 0.0});

    Shape* shapes[] = {&rectangle, &regular, &quad};

    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    point_t point{};
    double coefficient = 0.0;

    if(!(std::cin >> point.x >> point.y >> coefficient) ||
      !std::isfinite(point.x) || !std::isfinite(point.y) ||
      !std::isfinite(coefficient) || coefficient <= 0.0)
    {
      throw std::invalid_argument("wrong arguments");
    }

    std::cout << std::fixed << std::setprecision(6);

    std::cout << "Before scaling:\n";

    printShapes(shapes, count);

    scaleShapes(shapes, count, point, coefficient);

    std::cout << "After scaling:\n";

    printShapes(shapes, count);
  } catch (const std::exception& error)
  {
    std::cerr << error.what() << "\n";

    return FATAL_ERROR;
  }
  
  return 0;
}
