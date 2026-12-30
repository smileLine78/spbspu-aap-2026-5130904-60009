#include "geometry.hpp"
#include <cmath>
#include <stdexcept>

void sokolova::checkScaleFactor(double factor)
{
  if (factor <= 0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
}

void sokolova::scaleShapes(Shape *const shapes[], std::size_t count, const point_t &pivot, double factor)
{
  for (std::size_t i = 0; i < count; ++i) {
    Shape &shape = *shapes[i];
    const point_t center = shape.getFrameRect().pos;
    const double x = pivot.x + factor * (center.x - pivot.x);
    const double y = pivot.y + factor * (center.y - pivot.y);
    shape.scale(factor);
    shape.move({x, y});
  }
}

sokolova::rectangle_t sokolova::getCommonFrame(const Shape *const shapes[], std::size_t count)
{
  if (count == 0) {
    throw std::invalid_argument("Cannot get the frame of an empty array");
  }
  constexpr double half = 0.5;
  const point_t first = shapes[0]->getFrameRect().pos;
  double left = first.x;
  double right = first.x;
  double bottom = first.y;
  double top = first.y;
  for (std::size_t i = 0; i < count; ++i) {
    const rectangle_t frame = shapes[i]->getFrameRect();
    const double half_width = frame.width * half;
    const double half_height = frame.height * half;
    left = std::fmin(left, frame.pos.x - half_width);
    right = std::fmax(right, frame.pos.x + half_width);
    bottom = std::fmin(bottom, frame.pos.y - half_height);
    top = std::fmax(top, frame.pos.y + half_height);
  }
  const double width = right - left;
  const double height = top - bottom;
  return {width, height, {left + width * half, bottom + height * half}};
}
