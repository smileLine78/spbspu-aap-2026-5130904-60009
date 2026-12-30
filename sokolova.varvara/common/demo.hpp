#ifndef DEMO_HPP
#define DEMO_HPP

#include <cstddef>
#include "shape.hpp"

namespace sokolova {
  constexpr std::size_t shape_count = 6;
  using shape_array_t = Shape *[shape_count];
  using demo_func_t = void (*)(const shape_array_t &);

  void processShapes(const shape_array_t &shapes);
  int runDemo(demo_func_t demo);
}

#endif
