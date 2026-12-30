#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "shape.hpp"

namespace sokolova {
  class Square final: public Shape {
  public:
    Square(const point_t &center, double side);
    Shape *clone() const override;
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t &pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double factor) override;

  private:
    point_t center_;
    double side_;
  };
}

#endif
