#include "./ellipse.hpp"
#include <stdexcept>

namespace shulzhenko
{

  constexpr double pi = 3.14159265;

  Ellipse::Ellipse(double radius_x, double radius_y, const point_t &center):
    radius_x_(radius_x),
    radius_y_(radius_y),
    pos_(center)
  {
    if (radius_x <= 0.0 || radius_y <= 0.0)
    {
      throw std::invalid_argument("Invalid ellipse");
    }
  }

  double Ellipse::getArea() const
  {
    return pi * radius_x_ * radius_y_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {2 * radius_x_, 2 * radius_y_, pos_};
  }

  void Ellipse::move(const point_t &pos)
  {
    pos_ = pos;
  }

  void Ellipse::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Ellipse::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    radius_x_ *= factor;
    radius_y_ *= factor;
  }

  Shape *Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
