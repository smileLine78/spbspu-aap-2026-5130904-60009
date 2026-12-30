#include "circle.hpp"

#include <cmath>
#include <stdexcept>

namespace vezovsky
{

  const double pi = std::acos(-1.0);

  Circle::Circle(point_t pos, double radius):
    pos_(pos),
    radius_(radius)
  {
    if (radius <= 0.0)
    {
      throw std::invalid_argument("Circle: radius must be positive");
    }
  }

  Shape* Circle::clone() const
  {
    return new Circle(*this);
  }

  double Circle::getArea() const
  {
    return pi * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const
  {
    const double diameter = radius_ + radius_;
    return {diameter, diameter, pos_};
  }

  void Circle::move(point_t p)
  {
    pos_ = p;
  }

  void Circle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Circle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Circle: scale factor must be positive");
    }
    radius_ *= k;
  }

}
