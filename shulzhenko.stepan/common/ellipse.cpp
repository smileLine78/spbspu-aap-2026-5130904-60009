#include "./ellipse.hpp"
#include <stdexcept>

namespace shulzhenko
{

  constexpr double pi = 3.14159265;

  Ellipse::Ellipse(double radius_x, double radius_y, const point_t &center):
    frame_{2 * radius_x, 2 * radius_y, center}
  {
    if (radius_x <= 0.0 || radius_y <= 0.0)
    {
      throw std::invalid_argument("Invalid ellipse");
    }
  }

  double Ellipse::getArea() const
  {
    return pi * (frame_.width / 2) * (frame_.height / 2);
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return frame_;
  }

  void Ellipse::move(const point_t &pos)
  {
    frame_.pos = pos;
  }

  void Ellipse::move(double dx, double dy)
  {
    frame_.pos.x += dx;
    frame_.pos.y += dy;
  }

  void Ellipse::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    frame_.width *= factor;
    frame_.height *= factor;
  }
  Shape *Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
