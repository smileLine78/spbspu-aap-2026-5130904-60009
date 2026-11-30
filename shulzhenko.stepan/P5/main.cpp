#include <exception>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/concave.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"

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

  void printFrame(std::ostream &out, const rectangle_t &frame)
  {
    out << "frame: center (" << frame.pos.x << ", " << frame.pos.y << ")";
    out << ", width " << frame.width << ", height " << frame.height;
  }

  void printState(std::ostream &out, const char *label, const Shape &shape)
  {
    out << label << ":\n";
    out << "  area: " << shape.getArea() << '\n';
    out << "  ";
    printFrame(out, shape.getFrameRect());
    out << '\n';
  }

  void readParameters(std::istream &in, point_t &pivot, double &factor)
  {
    if (!(in >> pivot.x >> pivot.y >> factor))
    {
      throw std::invalid_argument("Expected 3 numbers: x, y, factor");
    }

    char extra = 0;
    if (in >> extra)
    {
      throw std::invalid_argument("Unexpected characters after input");
    }

    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
  }

  void scaleShape(Shape &shape, const point_t &pivot, double factor)
  {
    const point_t before = shape.getFrameRect().pos;
    shape.move(pivot);
    const point_t after = shape.getFrameRect().pos;

    const double dx = (before.x - after.x) * factor;
    const double dy = (before.y - after.y) * factor;

    shape.scale(factor);
    shape.move(dx, dy);
  }

  int run()
  {
    Rectangle rectangle1(rect1_width, rect1_height, rect1_center);
    Rectangle rectangle2(rect2_width, rect2_height, rect2_center);
    Ellipse ellipse1(ellipse1_radius_x, ellipse1_radius_y, ellipse1_center);
    Ellipse ellipse2(ellipse2_radius_x, ellipse2_radius_y, ellipse2_center);
    Concave concave1(concave1_p1, concave1_p2, concave1_p3, concave1_p4);
    Concave concave2(concave2_p1, concave2_p2, concave2_p3, concave2_p4);

    printState(std::cout, "rectangle1, initial state", rectangle1);
    printState(std::cout, "rectangle2, initial state", rectangle2);
    printState(std::cout, "ellipse1, initial state", ellipse1);
    printState(std::cout, "ellipse2, initial state", ellipse2);
    printState(std::cout, "concave1, initial state", concave1);
    printState(std::cout, "concave2, initial state", concave2);
    std::cout << '\n';

    point_t pivot = {0.0, 0.0};
    double factor = 1.0;
    readParameters(std::cin, pivot, factor);

    scaleShape(rectangle1, pivot, factor);
    scaleShape(rectangle2, pivot, factor);
    scaleShape(ellipse1, pivot, factor);
    scaleShape(ellipse2, pivot, factor);
    scaleShape(concave1, pivot, factor);
    scaleShape(concave2, pivot, factor);

    printState(std::cout, "rectangle1, after scale", rectangle1);
    printState(std::cout, "rectangle2, after scale", rectangle2);
    printState(std::cout, "ellipse1, after scale", ellipse1);
    printState(std::cout, "ellipse2, after scale", ellipse2);
    printState(std::cout, "concave1, after scale", concave1);
    printState(std::cout, "concave2, after scale", concave2);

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
