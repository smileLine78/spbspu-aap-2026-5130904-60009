#include "rectangle.hpp"
#include <stdexcept>

namespace shulzhenko
{
  Rectangle::Rectangle(double width, double height, const point_t &center):
    pos_(center),
    width_(width),
    height_(height)
  {
    if (width <= 0.0 || height <= 0.0)
    {
      throw std::invalid_argument("Invalid rectangle");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, pos_};
  }

  void Rectangle::move(const point_t &pos)
  {
    pos_ = pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    width_ *= factor;
    height_ *= factor;
  }

  Shape *Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
