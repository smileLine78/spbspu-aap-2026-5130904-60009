#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace sokolova {
  class Rectangle final: public Shape {
  public:
    Rectangle(const point_t &center, double width, double height);
    Shape *clone() const override;
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t &pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double factor) override;

  private:
    point_t center_;
    double width_;
    double height_;
  };
}

#endif
