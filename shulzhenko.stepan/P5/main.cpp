#include <algorithm>
#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/concave.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/shape-utils.hpp"

namespace shulzhenko
{
  constexpr double rect1_width = 4.0;
  constexpr double rect1_height = 2.0;
  constexpr point_t rect1_center = {0.0, 0.0};

  constexpr double rect2_width = 1.5;
  constexpr double rect2_height = 6.0;
  constexpr point_t rect2_center = {-3.0, 2.0};

  constexpr double ellipse1_radius_x = 3.0;
  constexpr double ellipse1_radius_y = 2.0;
  constexpr point_t ellipse1_center = {1.0, 1.0};

  constexpr double ellipse2_radius_x = 1.0;
  constexpr double ellipse2_radius_y = 1.0;
  constexpr point_t ellipse2_center = {0.0, 0.0};

  constexpr point_t concave1_p1 = {0.0, 0.0};
  constexpr point_t concave1_p2 = {2.0, 5.0};
  constexpr point_t concave1_p3 = {4.0, 0.0};
  constexpr point_t concave1_p4 = {2.0, 2.0};

  constexpr point_t concave2_p1 = {0.0, 0.0};
  constexpr point_t concave2_p2 = {3.0, 1.0};
  constexpr point_t concave2_p3 = {6.0, 0.0};
  constexpr point_t concave2_p4 = {6.0, 4.0};

  double getTotalArea(const Shape *const *shapes, std::size_t count)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      total += shapes[i]->getArea();
    }
    return total;
  }

  rectangle_t getTotalFrame(const Shape *const *shapes, std::size_t count)
  {
    if (count == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / 2;
    double right = first.pos.x + first.width / 2;
    double bottom = first.pos.y - first.height / 2;
    double top = first.pos.y + first.height / 2;

    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width / 2);
      right = std::max(right, frame.pos.x + frame.width / 2);
      bottom = std::min(bottom, frame.pos.y - frame.height / 2);
      top = std::max(top, frame.pos.y + frame.height / 2);
    }

    const point_t center = {(left + right) / 2, (bottom + top) / 2};
    return {right - left, top - bottom, center};
  }

  void scaleShapes(Shape *const *shapes, std::size_t count, const point_t &pivot, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleShape(*shapes[i], pivot, factor);
    }
  }

  void printShapes(std::ostream &out, const Shape *const *shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      out << "shape " << (i + 1) << ":\n";
      out << "  area: " << shapes[i]->getArea() << '\n';
      out << "  ";
      printFrame(out, shapes[i]->getFrameRect());
      out << '\n';
    }

    out << "total area: " << getTotalArea(shapes, count) << '\n';
    out << "total frame: ";
    printFrame(out, getTotalFrame(shapes, count));
    out << '\n';
  }

  int run()
  {
    Rectangle rectangle1(rect1_width, rect1_height, rect1_center);
    Rectangle rectangle2(rect2_width, rect2_height, rect2_center);
    Ellipse ellipse1(ellipse1_radius_x, ellipse1_radius_y, ellipse1_center);
    Ellipse ellipse2(ellipse2_radius_x, ellipse2_radius_y, ellipse2_center);
    Concave concave1(concave1_p1, concave1_p2, concave1_p3, concave1_p4);
    Concave concave2(concave2_p1, concave2_p2, concave2_p3, concave2_p4);

    Shape *shapes[] = {&rectangle1, &rectangle2, &ellipse1, &ellipse2, &concave1, &concave2};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before scaling:\n";
    printShapes(std::cout, shapes, count);
    std::cout << '\n';

    point_t pivot = {0.0, 0.0};
    double factor = 1.0;
    readParameters(std::cin, pivot, factor);

    scaleShapes(shapes, count, pivot, factor);

    std::cout << "After scaling:\n";
    printShapes(std::cout, shapes, count);

    return 0;
  }
}

int main()
{
  try
  {
    return shulzhenko::run();
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
}
