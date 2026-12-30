#include "./composite-shape.hpp"
#include <stdexcept>
#include <utility>
#include "./shape.hpp"

namespace shulzhenko
{
  namespace
  {
    constexpr std::size_t initial_capacity = 4;
    constexpr std::size_t growth_factor = 2;
    constexpr const char *invalid_index_message = "Invalid index";
  }

  CompositeShape::CompositeShape(const CompositeShape &other)
  {
    reserve(other.size_);
    try
    {
      for (std::size_t i = 0; i < other.size_; ++i)
      {
        shapes_[size_] = other.shapes_[i]->clone();
        ++size_;
      }
    }
    catch (...)
    {
      release();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    CompositeShape copy(other);
    swap(copy);
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    CompositeShape moved(std::move(other));
    swap(moved);
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    release();
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range(invalid_index_message);
    }
    if (size_ == capacity_)
    {
      const std::size_t new_capacity = (capacity_ == 0) ? initial_capacity : (capacity_ * growth_factor);
      reserve(new_capacity);
    }

    Shape *const copy = shape.clone();
    for (std::size_t i = size_; i > index; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[index] = copy;
    ++size_;
  }

  Shape &CompositeShape::first()
  {
    return at(0);
  }

  const Shape &CompositeShape::first() const
  {
    return at(0);
  }

  Shape &CompositeShape::last()
  {
    return at(size_ - 1);
  }

  const Shape &CompositeShape::last() const
  {
    return at(size_ - 1);
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range(invalid_index_message);
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range(invalid_index_message);
    }
    return *shapes_[index];
  }

  Shape &CompositeShape::get(std::size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const noexcept
  {
    return *shapes_[index];
  }

  bool CompositeShape::remove(std::size_t index) noexcept
  {
    if (index >= size_)
    {
      return false;
    }
    delete shapes_[index];
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      shapes_[i - 1] = shapes_[i];
    }
    --size_;
    return true;
  }

  bool CompositeShape::dropFirst() noexcept
  {
    return remove(0);
  }

  bool CompositeShape::dropLast() noexcept
  {
    if (size_ == 0)
    {
      return false;
    }
    return remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    size_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  void CompositeShape::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_)
    {
      return;
    }
    Shape **const new_shapes = new Shape *[new_capacity];
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = new_capacity;
  }

  void CompositeShape::shrink()
  {
    if (capacity_ == size_)
    {
      return;
    }
    Shape **new_shapes = nullptr;
    if (size_ > 0)
    {
      new_shapes = new Shape *[size_];
      for (std::size_t i = 0; i < size_; ++i)
      {
        new_shapes[i] = shapes_[i];
      }
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = size_;
  }

  std::size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void CompositeShape::release() noexcept
  {
    clear();
    delete[] shapes_;
    shapes_ = nullptr;
    capacity_ = 0;
  }
}
