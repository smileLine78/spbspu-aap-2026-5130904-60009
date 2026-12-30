#include "demo.hpp"
#include <cctype>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include "diamond.hpp"
#include "geometry.hpp"
#include "rectangle.hpp"
#include "square.hpp"

namespace sokolova {
  constexpr int success = 0;
  constexpr int input_error = 1;
  constexpr int io_error = 2;
  constexpr int precision = 12;

  static bool readCoordinate(std::istream &in, double &value)
  {
    return (in >> value) && (std::isspace(in.peek()) != 0);
  }

  static double readScale(std::istream &in, point_t &pivot)
  {
    double factor = 0.0;
    if (!readCoordinate(in, pivot.x) || !readCoordinate(in, pivot.y) || !(in >> factor)) {
      throw std::invalid_argument("Expected two coordinates and a scale factor");
    }
    char ch = '\0';
    while (in.get(ch) && ch != '\n') {
      if (!std::isspace(static_cast< unsigned char >(ch))) {
        throw std::invalid_argument("Unexpected data after the scale factor");
      }
    }
    return factor;
  }

  static void printRow(std::ostream &out, double area, const rectangle_t &frame)
  {
    out << area << ' ' << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y << '\n';
  }

  static void printReport(std::ostream &out, const char *title, const shape_array_t &shapes)
  {
    out << title << '\n';
    double total = 0.0;
    for (const Shape *const shape : shapes) {
      const double area = shape->getArea();
      total += area;
      printRow(out, area, shape->getFrameRect());
    }
    out << "Total: ";
    printRow(out, total, getCommonFrame(shapes, shape_count));
    if (!out.flush()) {
      throw std::runtime_error("Output failure");
    }
  }

  static void runExamples(demo_func_t demo)
  {
    constexpr rectangle_t first_rect{6.0, 4.0, {-3.0, 1.0}};
    constexpr rectangle_t second_rect{2.0, 5.0, {4.0, -2.0}};
    constexpr point_t first_center{1.0, 3.0};
    constexpr point_t second_center{-2.0, -3.0};
    constexpr double first_side = 2.0;
    constexpr double second_side = 3.0;
    constexpr rectangle_t first_diamond{8.0, 4.0, {2.0, 0.0}};
    constexpr rectangle_t second_diamond{2.0, 6.0, {-1.0, 2.0}};

    Rectangle rect_one(first_rect.pos, first_rect.width, first_rect.height);
    Rectangle rect_two(second_rect.pos, second_rect.width, second_rect.height);
    Square square_one(first_center, first_side);
    Square square_two(second_center, second_side);
    Diamond diamond_one(first_diamond.pos, first_diamond.width, first_diamond.height);
    Diamond diamond_two(second_diamond.pos, second_diamond.width, second_diamond.height);
    const shape_array_t shapes{&rect_one, &rect_two, &square_one, &square_two, &diamond_one, &diamond_two};

    demo(shapes);
  }
}

void sokolova::processShapes(const shape_array_t &shapes)
{
  std::cout << std::setprecision(precision);
  printReport(std::cout, "Before scaling:", shapes);
  point_t pivot{};
  const double factor = readScale(std::cin, pivot);
  scaleShapes(shapes, shape_count, pivot, factor);
  printReport(std::cout, "After scaling:", shapes);
}

int sokolova::runDemo(demo_func_t demo)
{
  try {
    std::ios::sync_with_stdio(false);
    std::cin.exceptions(std::ios::badbit);
    runExamples(demo);
    return success;
  } catch (const std::invalid_argument &error) {
    std::cerr << error.what() << '\n';
    return input_error;
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return io_error;
  }
}
