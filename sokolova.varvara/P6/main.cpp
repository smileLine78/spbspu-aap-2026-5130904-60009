#include <cstddef>
#include "../common/composite-shape.hpp"
#include "../common/demo.hpp"

namespace sokolova {
  static void processComposite(const shape_array_t &examples)
  {
    CompositeShape group;
    for (const Shape *const shape : examples) {
      group.append(*shape);
    }

    shape_array_t shapes{};
    for (std::size_t i = 0; i < group.size(); ++i) {
      shapes[i] = &group.get(i);
    }
    processShapes(shapes);
  }
}

int main()
{
  return sokolova::runDemo(sokolova::processComposite);
}
