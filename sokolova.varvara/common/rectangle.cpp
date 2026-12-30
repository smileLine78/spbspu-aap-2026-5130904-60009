#include "rectangle.hpp"
#include <stdexcept>
#include "geometry.hpp"

sokolova::Rectangle::Rectangle(const point_t &center, double width, double height):
  center_(center),
  width_(width),
  height_(height)
{
  if (width <= 0 || height <= 0) {
    throw std::invalid_argument("Rectangle dimensions must be positive");
  }
}

sokolova::Shape *sokolova::Rectangle::clone() const
{
  return new Rectangle(*this);
}

double sokolova::Rectangle::getArea() const noexcept
{
  return width_ * height_;
}

sokolova::rectangle_t sokolova::Rectangle::getFrameRect() const noexcept
{
  return {width_, height_, center_};
}

void sokolova::Rectangle::move(const point_t &pos) noexcept
{
  center_ = pos;
}

void sokolova::Rectangle::move(double dx, double dy) noexcept
{
  center_.x += dx;
  center_.y += dy;
}

void sokolova::Rectangle::scale(double factor)
{
  checkScaleFactor(factor);
  width_ *= factor;
  height_ *= factor;
}
