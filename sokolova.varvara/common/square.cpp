#include "square.hpp"
#include <stdexcept>
#include "geometry.hpp"

sokolova::Square::Square(const point_t &center, double side):
  center_(center),
  side_(side)
{
  if (side <= 0) {
    throw std::invalid_argument("Square side must be positive");
  }
}

sokolova::Shape *sokolova::Square::clone() const
{
  return new Square(*this);
}

double sokolova::Square::getArea() const noexcept
{
  return side_ * side_;
}

sokolova::rectangle_t sokolova::Square::getFrameRect() const noexcept
{
  return {side_, side_, center_};
}

void sokolova::Square::move(const point_t &pos) noexcept
{
  center_ = pos;
}

void sokolova::Square::move(double dx, double dy) noexcept
{
  center_.x += dx;
  center_.y += dy;
}

void sokolova::Square::scale(double factor)
{
  checkScaleFactor(factor);
  side_ *= factor;
}
