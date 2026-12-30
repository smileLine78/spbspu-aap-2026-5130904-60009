#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "shape.hpp"

namespace vezovsky
{

  class Square: public Shape
  {
  public:
    Square(point_t pos, double side);

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t pos_;
    double side_;
  };

}

#endif
