#include "./shape-utils.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include "./shape.hpp"

namespace shulzhenko
{
  namespace
  {
    constexpr const char *invalid_factor_message = "Scale factor must be positive";
  }

  rectangle_t mergeFrames(const rectangle_t &first, const rectangle_t &second)
  {
    const double first_left = first.pos.x - first.width / 2;
    const double first_right = first.pos.x + first.width / 2;
    const double first_bottom = first.pos.y - first.height / 2;
    const double first_top = first.pos.y + first.height / 2;

    const double second_left = second.pos.x - second.width / 2;
    const double second_right = second.pos.x + second.width / 2;
    const double second_bottom = second.pos.y - second.height / 2;
    const double second_top = second.pos.y + second.height / 2;

    const double left = std::min(first_left, second_left);
    const double right = std::max(first_right, second_right);
    const double bottom = std::min(first_bottom, second_bottom);
    const double top = std::max(first_top, second_top);

    const point_t center = {(left + right) / 2, (bottom + top) / 2};
    return {right - left, top - bottom, center};
  }

  void scaleShape(Shape &shape, const point_t &pivot, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument(invalid_factor_message);
    }

    const point_t before = shape.getFrameRect().pos;
    shape.move(pivot);
    const point_t after = shape.getFrameRect().pos;

    const double dx = (before.x - after.x) * factor;
    const double dy = (before.y - after.y) * factor;

    shape.scale(factor);
    shape.move(dx, dy);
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
      throw std::invalid_argument(invalid_factor_message);
    }
  }

  void printFrame(std::ostream &out, const rectangle_t &frame)
  {
    out << "frame: center (" << frame.pos.x << ", " << frame.pos.y << ")";
    out << ", width " << frame.width << ", height " << frame.height;
  }

  void printShape(std::ostream &out, const Shape &shape)
  {
    out << "  area: " << shape.getArea() << '\n';
    out << "  ";
    printFrame(out, shape.getFrameRect());
    out << '\n';
  }
}
