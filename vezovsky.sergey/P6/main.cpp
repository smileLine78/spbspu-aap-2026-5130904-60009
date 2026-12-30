#include <cstddef>
#include <exception>
#include <iostream>
#include "../common/composite-shape.hpp"
#include "../common/scaling-demo.hpp"

int main()
{
  try
  {
    vezovsky::DemoFigures figures = vezovsky::makeDemoFigures();
    vezovsky::shape_array_t shapes{};
    vezovsky::fillDemoView(figures, shapes);

    vezovsky::CompositeShape composite;
    for (const vezovsky::Shape* const shape : shapes)
    {
      composite.append(*shape);
    }
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      shapes[i] = &composite.get(i);
    }
    return vezovsky::runScalingDemo(shapes);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return vezovsky::error_code;
  }
}
