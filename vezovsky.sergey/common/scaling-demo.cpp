#include "scaling-demo.hpp"
#include <cctype>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace vezovsky
{
  constexpr double half = 0.5;
  constexpr double one = 1.0;
  constexpr double infinity = std::numeric_limits< double >::infinity();
  constexpr int success_code = 0;

  static bool isFinite(double value) noexcept
  {
    return (value == value) && (value != infinity) && (value != -infinity);
  }

  static rectangle_t totalFrame(const shape_array_t& shapes)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width * half;
    double right = first.pos.x + first.width * half;
    double bottom = first.pos.y - first.height * half;
    double top = first.pos.y + first.height * half;

    for (std::size_t i = 1; i < demo_shape_count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      const double l = frame.pos.x - frame.width * half;
      const double r = frame.pos.x + frame.width * half;
      const double b = frame.pos.y - frame.height * half;
      const double t = frame.pos.y + frame.height * half;
      left = (l < left) ? l : left;
      right = (r > right) ? r : right;
      bottom = (b < bottom) ? b : bottom;
      top = (t > top) ? t : top;
    }

    return {right - left, top - bottom, {left * half + right * half, bottom * half + top * half}};
  }

  static void printFrame(const rectangle_t& frame)
  {
    std::cout << "width = " << frame.width << ", height = " << frame.height;
    std::cout << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  static void printReport(const char* heading, const shape_array_t& shapes)
  {
    const char* const names[] = {"Rectangle 1", "Rectangle 2", "Circle 1", "Circle 2", "Square 1", "Square 2"};
    std::cout << heading << '\n';
    double area = 0.0;
    for (std::size_t i = 0; i < demo_shape_count; ++i)
    {
      const Shape& shape = *shapes[i];
      const double item_area = shape.getArea();
      area += item_area;
      std::cout << names[i] << ":\n";
      std::cout << "  area = " << item_area << "\n  frame: ";
      printFrame(shape.getFrameRect());
    }
    std::cout << "Total area = " << area << "\nTotal frame: ";
    printFrame(totalFrame(shapes));
  }

  static bool readCoordinate(double& value)
  {
    return (std::cin >> value) && (std::cin.eof() || (std::isspace(std::cin.peek()) != 0));
  }

  static bool readParameters(point_t& pivot, double& factor)
  {
    if (!readCoordinate(pivot.x) || !readCoordinate(pivot.y) || !(std::cin >> factor))
    {
      return false;
    }

    char next = '\0';
    while (std::cin.get(next) && next != '\n')
    {
      if (std::isspace(static_cast< unsigned char >(next)) == 0)
      {
        return false;
      }
    }
    return !std::cin.bad() && isFinite(pivot.x) && isFinite(pivot.y) && isFinite(factor) && (factor > 0.0);
  }

  static void scaleAll(const shape_array_t& shapes, const point_t& pivot, double factor)
  {
    if (factor == one)
    {
      return;
    }
    double total_area = 0.0;
    for (Shape* shape : shapes)
    {
      const point_t center = shape->getFrameRect().pos;
      const double dx = (pivot.x - center.x) * (one - factor);
      const double dy = (pivot.y - center.y) * (one - factor);
      shape->scale(factor);
      shape->move(dx, dy);

      const rectangle_t frame = shape->getFrameRect();
      const double area = shape->getArea();
      if (!isFinite(frame.pos.x) || !isFinite(frame.pos.y) || !isFinite(frame.width) || !isFinite(frame.height)
          || (frame.width <= 0.0) || (frame.height <= 0.0) || !isFinite(area) || (area <= 0.0))
      {
        throw std::range_error("scaled shape is out of range");
      }
      total_area += area;
    }
    const rectangle_t frame = totalFrame(shapes);
    if (!isFinite(total_area) || !isFinite(frame.width) || !isFinite(frame.height) || (frame.width <= 0.0)
        || (frame.height <= 0.0))
    {
      throw std::range_error("total area or bounding rectangle is out of range");
    }
  }

  DemoFigures makeDemoFigures()
  {
    const point_t rectangle1_pos{1.0, -0.3};
    const point_t rectangle2_pos{2.7, -10.5};
    const double rectangle1_width = 10.0;
    const double rectangle1_height = 20.0;
    const double rectangle2_width = 3.0;
    const double rectangle2_height = 0.5;
    const point_t circle1_pos{0.0, 0.0};
    const point_t circle2_pos{-5.0, 4.0};
    const double circle1_radius = 2.0;
    const double circle2_radius = 1.5;
    const point_t square1_pos{3.0, 3.0};
    const point_t square2_pos{-2.0, -6.0};
    const double square1_side = 4.0;
    const double square2_side = 1.0;

    return {Rectangle(rectangle1_pos, rectangle1_width, rectangle1_height),
        Rectangle(rectangle2_pos, rectangle2_width, rectangle2_height), Circle(circle1_pos, circle1_radius),
        Circle(circle2_pos, circle2_radius), Square(square1_pos, square1_side), Square(square2_pos, square2_side)};
  }

  void fillDemoView(DemoFigures& figures, shape_array_t& view) noexcept
  {
    const shape_array_t shapes{&figures.rectangle1, &figures.rectangle2, &figures.circle1, &figures.circle2,
        &figures.square1, &figures.square2};
    for (std::size_t i = 0; i < demo_shape_count; ++i)
    {
      view[i] = shapes[i];
    }
  }

  int runScalingDemo(const shape_array_t& shapes)
  {
    printReport("--- Before scaling ---", shapes);
    std::cout << "Enter point (x y) and scale factor: ";
    point_t pivot{};
    double factor = 0.0;
    if (!readParameters(pivot, factor))
    {
      std::cerr << "Error: wrong input\n";
      return error_code;
    }

    scaleAll(shapes, pivot, factor);
    printReport("--- After scaling ---", shapes);
    std::cout.flush();
    if (!std::cout)
    {
      std::cerr << "Error: cannot write report\n";
      return error_code;
    }
    return success_code;
  }
}
