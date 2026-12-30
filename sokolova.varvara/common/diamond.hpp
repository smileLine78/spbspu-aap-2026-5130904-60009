#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace sokolova {
  class Diamond final: public Shape {
  public:
    Diamond(const point_t &center, double horizontal, double vertical);
    Shape *clone() const override;
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t &pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double factor) override;

  private:
    point_t center_;
    double horizontal_;
    double vertical_;
  };
}

#endif
