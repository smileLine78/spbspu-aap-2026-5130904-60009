#include "rectangle.hpp"

#include <stdexcept>

namespace vezovsky
{

  Rectangle::Rectangle(point_t pos, double width, double height):
    pos_(pos),
    width_(width),
    height_(height)
  {
    if (width <= 0.0 || height <= 0.0)
    {
      throw std::invalid_argument("Rectangle: width and height must be positive");
    }
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, pos_};
  }

  void Rectangle::move(point_t p)
  {
    pos_ = p;
  }

  void Rectangle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Rectangle: scale factor must be positive");
    }
    width_ *= k;
    height_ *= k;
  }

}
