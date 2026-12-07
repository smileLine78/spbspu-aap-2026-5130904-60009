  #ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP
#include <iosfwd>
#include "./base-types.hpp"

namespace shulzhenko
{
  class Shape;

  rectangle_t mergeFrames(const rectangle_t &first, const rectangle_t &second);
  void scaleShape(Shape &shape, const point_t &pivot, double factor);
  void readParameters(std::istream &in, point_t &pivot, double &factor);
  void printFrame(std::ostream &out, const rectangle_t &frame);
  void printShape(std::ostream &out, const Shape &shape);
}

#endif