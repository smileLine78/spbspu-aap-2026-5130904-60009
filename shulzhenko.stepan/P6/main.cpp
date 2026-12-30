#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/composite-shape.hpp"
#include "../common/concave.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"

namespace shulzhenko
{
  constexpr int invalid_input = 1;
  constexpr int internal_error = 2;
  constexpr const char *error_prefix = "Error: ";

  constexpr double rect_width = 4.0;
  constexpr double rect_height = 2.0;
  constexpr point_t rect_center = {0.0, 0.0};
  constexpr std::size_t concave_position = 1;

  constexpr double ellipse_rx = 3.0;
  constexpr double ellipse_ry = 2.0;
  constexpr point_t ellipse_center = {1.0, 1.0};

  constexpr point_t concave_p1 = {0.0, 0.0};
  constexpr point_t concave_p2 = {2.0, 5.0};
  constexpr point_t concave_p3 = {4.0, 0.0};
  constexpr point_t concave_p4 = {2.0, 2.0};

  double getTotalArea(const CompositeShape &shapes)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      total += shapes.get(i).getArea();
    }
    return total;
  }

  rectangle_t getTotalFrame(const CompositeShape &shapes)
  {
    if (shapes.empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    rectangle_t total = shapes.first().getFrameRect();
    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      total = mergeFrames(total, shapes.get(i).getFrameRect());
    }
    return total;
  }

  void scaleShapes(CompositeShape &shapes, const point_t &pivot, double factor)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      scaleShape(shapes.get(i), pivot, factor);
    }
  }

  void printShapes(std::ostream &out, const char *title, const CompositeShape &shapes)
  {
    out << title << '\n';
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      out << "shape " << (i + 1) << ":\n";
      printShape(out, shapes.get(i));
    }
    out << "total area: " << getTotalArea(shapes) << '\n';
    out << "total ";
    printFrame(out, getTotalFrame(shapes));
    out << '\n';
  }

  int run()
  {
    CompositeShape shapes;
    shapes.append(Rectangle(rect_width, rect_height, rect_center));
    shapes.preappend(Ellipse(ellipse_rx, ellipse_ry, ellipse_center));
    shapes.add(concave_position, Concave(concave_p1, concave_p2, concave_p3, concave_p4));

    const CompositeShape backup(shapes);

    printShapes(std::cout, "Before scaling:", shapes);

    point_t pivot = {0.0, 0.0};
    double factor = 0.0;
    readParameters(std::cin, pivot, factor);

    scaleShapes(shapes, pivot, factor);

    printShapes(std::cout, "After scaling:", shapes);
    printShapes(std::cout, "Copy made before scaling:", backup);

    return 0;
  }
}

int main()
{
  try
  {
    return shulzhenko::run();
  }
  catch (const std::invalid_argument &e)
  {
    std::cerr << shulzhenko::error_prefix << e.what() << '\n';
    return shulzhenko::invalid_input;
  }
  catch (const std::exception &e)
  {
    std::cerr << shulzhenko::error_prefix << e.what() << '\n';
    return shulzhenko::internal_error;
  }
}
