#include "diamond.hpp"
#include <stdexcept>
#include "geometry.hpp"

sokolova::Diamond::Diamond(const point_t &center, double horizontal, double vertical):
  center_(center),
  horizontal_(horizontal),
  vertical_(vertical)
{
  if (horizontal <= 0 || vertical <= 0) {
    throw std::invalid_argument("Diamond diagonals must be positive");
  }
}

sokolova::Shape *sokolova::Diamond::clone() const
{
  return new Diamond(*this);
}

double sokolova::Diamond::getArea() const noexcept
{
  constexpr double half = 0.5;
  return half * horizontal_ * vertical_;
}

sokolova::rectangle_t sokolova::Diamond::getFrameRect() const noexcept
{
  return {horizontal_, vertical_, center_};
}

void sokolova::Diamond::move(const point_t &pos) noexcept
{
  center_ = pos;
}

void sokolova::Diamond::move(double dx, double dy) noexcept
{
  center_.x += dx;
  center_.y += dy;
}

void sokolova::Diamond::scale(double factor)
{
  checkScaleFactor(factor);
  horizontal_ *= factor;
  vertical_ *= factor;
}
