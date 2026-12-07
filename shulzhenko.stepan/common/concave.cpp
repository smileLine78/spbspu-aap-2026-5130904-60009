#include "./concave.hpp"
#include <stdexcept>
#include <algorithm>
#include <cmath>

namespace shulzhenko
{
  Concave::Concave(const point_t &p1, const point_t &p2, const point_t &p3, const point_t &p4)
  {
    p_[0] = p1;
    p_[1] = p2;
    p_[2] = p3;
    p_[3] = p4;

    double cp[4] = {};
    for (int i = 0; i < 4; ++i)
    {
      const double dx1 = p_[(i + 1) % 4].x - p_[i].x;
      const double dy1 = p_[(i + 1) % 4].y - p_[i].y;
      const double dx2 = p_[(i + 2) % 4].x - p_[(i + 1) % 4].x;
      const double dy2 = p_[(i + 2) % 4].y - p_[(i + 1) % 4].y;
      cp[i] = dx1 * dy2 - dy1 * dx2;
    }

    int pos_count = 0;
    for (int i = 0; i < 4; ++i)
    {
      if (cp[i] > 0.0)
      {
        ++pos_count;
      }
    }

    int odd_index = -1;
    if (pos_count == 1)
    {
      for (int i = 0; i < 4; ++i)
      {
        if (cp[i] > 0.0)
        {
          odd_index = i;
          break;
        }
      }
    }
    else if (pos_count == 3)
    {
      for (int i = 0; i < 4; ++i)
      {
        if (cp[i] < 0.0)
        {
          odd_index = i;
          break;
        }
      }
    }

    if (odd_index == -1)
    {
      throw std::invalid_argument("Not a valid concave quadrilateral");
    }

    center_ = p_[(odd_index + 1) % 4];
  }

  double Concave::getArea() const
  {
    double sum = 0.0;
    for (int i = 0; i < 4; ++i)
    {
      const point_t &a = p_[i];
      const point_t &b = p_[(i + 1) % 4];
      sum += a.x * b.y - b.x * a.y;
    }
    return std::abs(sum) / 2;
  }

  rectangle_t Concave::getFrameRect() const
  {
    const double min_x = std::min({p_[0].x, p_[1].x, p_[2].x, p_[3].x});
    const double max_x = std::max({p_[0].x, p_[1].x, p_[2].x, p_[3].x});
    const double min_y = std::min({p_[0].y, p_[1].y, p_[2].y, p_[3].y});
    const double max_y = std::max({p_[0].y, p_[1].y, p_[2].y, p_[3].y});

    rectangle_t frame = {};
    frame.width = max_x - min_x;
    frame.height = max_y - min_y;
    frame.pos.x = min_x + frame.width / 2;
    frame.pos.y = min_y + frame.height / 2;
    return frame;
  }

  void Concave::move(double dx, double dy)
  {
    for (int i = 0; i < 4; ++i)
    {
      p_[i].x += dx;
      p_[i].y += dy;
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Concave::move(const point_t &pos)
  {
    const double dx = pos.x - center_.x;
    const double dy = pos.y - center_.y;
    move(dx, dy);
  }

  void Concave::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive");
    }
    for (int i = 0; i < 4; ++i)
    {
      p_[i].x = center_.x + (p_[i].x - center_.x) * coefficient;
      p_[i].y = center_.y + (p_[i].y - center_.y) * coefficient;
    }
  }

  Shape *Concave::clone() const
  {
    return new Concave(*this);
  }

}
