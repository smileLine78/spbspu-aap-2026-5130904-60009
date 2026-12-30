#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include <cstddef>
#include "shape.hpp"

namespace sokolova {
  void checkScaleFactor(double factor);
  void scaleShapes(Shape *const shapes[], std::size_t count, const point_t &pivot, double factor);
  rectangle_t getCommonFrame(const Shape *const shapes[], std::size_t count);
}

#endif
