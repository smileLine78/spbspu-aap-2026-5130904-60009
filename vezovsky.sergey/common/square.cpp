#include "square.hpp"

#include <stdexcept>

namespace vezovsky
{

  Square::Square(point_t pos, double side):
    pos_(pos),
    side_(side)
  {
    if (side <= 0.0)
    {
      throw std::invalid_argument("Square: side must be positive");
    }
  }

  Shape* Square::clone() const
  {
    return new Square(*this);
  }

  double Square::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Square::getFrameRect() const
  {
    return {side_, side_, pos_};
  }

  void Square::move(point_t p)
  {
    pos_ = p;
  }

  void Square::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Square::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Square: scale factor must be positive");
    }
    side_ *= k;
  }

}
