#ifndef SCALING_DEMO_HPP
#define SCALING_DEMO_HPP

#include <cstddef>
#include "circle.hpp"
#include "rectangle.hpp"
#include "square.hpp"

namespace vezovsky
{
  constexpr std::size_t demo_shape_count = 6;
  using shape_array_t = Shape* [demo_shape_count];

  struct DemoFigures
  {
    Rectangle rectangle1;
    Rectangle rectangle2;
    Circle circle1;
    Circle circle2;
    Square square1;
    Square square2;
  };

  constexpr int error_code = 1;

  DemoFigures makeDemoFigures();
  void fillDemoView(DemoFigures& figures, shape_array_t& view) noexcept;
  int runScalingDemo(const shape_array_t& shapes);
}

#endif
