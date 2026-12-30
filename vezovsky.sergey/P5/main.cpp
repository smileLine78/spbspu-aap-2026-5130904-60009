#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/circle.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"

namespace vezovsky
{
  const double rect1X = 1.0;
  const double rect1Y = -0.3;
  const double rect1Width = 10.0;
  const double rect1Height = 20.0;
  const double rect2X = 2.7;
  const double rect2Y = -10.5;
  const double rect2Width = 3.0;
  const double rect2Height = 0.5;
  const double circle1X = 0.0;
  const double circle1Y = 0.0;
  const double circle1Radius = 2.0;
  const double circle2X = -5.0;
  const double circle2Y = 4.0;
  const double circle2Radius = 1.5;
  const double square1X = 3.0;
  const double square1Y = 3.0;
  const double square1Side = 4.0;
  const double square2X = -2.0;
  const double square2Y = -6.0;
  const double square2Side = 1.0;
  const int successCode = 0;
  const int errorCode = 1;

  rectangle_t getTotalFrame(const Shape *const *shapes, size_t n)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / 2;
    double right = first.pos.x + first.width / 2;
    double bottom = first.pos.y - first.height / 2;
    double top = first.pos.y + first.height / 2;

    for (size_t i = 1; i < n; i++)
    {
      const rectangle_t r = shapes[i]->getFrameRect();
      const double l = r.pos.x - r.width / 2;
      const double rr = r.pos.x + r.width / 2;
      const double b = r.pos.y - r.height / 2;
      const double t = r.pos.y + r.height / 2;
      if (l < left)
      {
        left = l;
      }
      if (rr > right)
      {
        right = rr;
      }
      if (b < bottom)
      {
        bottom = b;
      }
      if (t > top)
      {
        top = t;
      }
    }
    return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
  }

  void printFrame(const rectangle_t &r)
  {
    std::cout << "width = " << r.width << ", height = " << r.height;
    std::cout << ", center = (" << r.pos.x << ", " << r.pos.y << ")\n";
  }

  void printShapes(const Shape *const *shapes, const char *const *names, size_t n)
  {
    double total = 0.0;
    for (size_t i = 0; i < n; i++)
    {
      const double area = shapes[i]->getArea();
      total += area;
      std::cout << names[i] << ":\n";
      std::cout << "  area = " << area << "\n";
      std::cout << "  frame: ";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << "Total area = " << total << "\n";
    std::cout << "Total frame: ";
    printFrame(getTotalFrame(shapes, n));
  }

  void scaleAll(Shape *const *shapes, size_t n, point_t p, double k)
  {
    for (size_t i = 0; i < n; i++)
    {
      const point_t c = shapes[i]->getFrameRect().pos;

      shapes[i]->scale(k);

      const double dx = (p.x - c.x) * (1.0 - k);
      const double dy = (p.y - c.y) * (1.0 - k);
      shapes[i]->move(dx, dy);
    }
  }

  void createShapes(Shape **shapes, size_t n)
  {
    shapes[0] = new Rectangle({rect1X, rect1Y}, rect1Width, rect1Height);
    shapes[1] = new Rectangle({rect2X, rect2Y}, rect2Width, rect2Height);
    shapes[2] = new Circle({circle1X, circle1Y}, circle1Radius);
    shapes[3] = new Circle({circle2X, circle2Y}, circle2Radius);
    shapes[4] = new Square({square1X, square1Y}, square1Side);
    shapes[n - 1] = new Square({square2X, square2Y}, square2Side);
  }
}

int main()
{
  const size_t n = 6;
  vezovsky::Shape *shapes[n] = {};
  const char *names[n] = {"Rectangle 1", "Rectangle 2", "Circle 1", "Circle 2", "Square 1", "Square 2"};

  try
  {
    vezovsky::createShapes(shapes, n);
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    for (size_t i = 0; i < n; i++)
    {
      delete shapes[i];
    }
    return vezovsky::errorCode;
  }

  std::cout << "--- Before scaling ---\n";
  vezovsky::printShapes(shapes, names, n);

  vezovsky::point_t p = {0.0, 0.0};
  double k = 0.0;
  std::cout << "Enter point (x y) and scale factor: ";
  if (!(std::cin >> p.x >> p.y >> k))
  {
    std::cerr << "Error: wrong input\n";
    for (size_t i = 0; i < n; i++)
    {
      delete shapes[i];
    }
    return vezovsky::errorCode;
  }

  int result = vezovsky::successCode;
  try
  {
    vezovsky::scaleAll(shapes, n, p, k);
    std::cout << "--- After scaling ---\n";
    vezovsky::printShapes(shapes, names, n);
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    result = vezovsky::errorCode;
  }

  for (size_t i = 0; i < n; i++)
  {
    delete shapes[i];
  }
  return result;
}
