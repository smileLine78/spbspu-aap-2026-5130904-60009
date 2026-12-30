#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include "shape.hpp"

namespace shulzhenko
{
  class Concave: public Shape
  {
  public:
    Concave(const point_t &p1, const point_t &p2, const point_t &p3, const point_t &p4);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(const point_t &pos) override;
    void scale(double coefficient) override;
    Shape *clone() const override;

  private:
    point_t p_[4];
    point_t center_;
  };
}

#endif
