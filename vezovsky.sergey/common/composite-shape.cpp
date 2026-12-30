#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

namespace vezovsky
{
  CompositeShape::CompositeShape() noexcept:
    data_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    CompositeShape()
  {
    if (!other.empty())
    {
      CompositeShape copy;
      copy.data_ = new Shape*[other.size_];
      while (copy.size_ < other.size_)
      {
        const std::size_t index = copy.size_;
        copy.data_[index] = other.data_[index]->clone();
        ++copy.size_;
      }
      swap(copy);
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    CompositeShape()
  {
    swap(other);
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape copy(other);
      swap(copy);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      swap(other);
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("insertion index out of range");
    }

    Shape** const expanded = new Shape*[size_ + 1];
    try
    {
      expanded[index] = shape.clone();
    }
    catch (...)
    {
      delete[] expanded;
      throw;
    }

    for (std::size_t i = 0; i < index; ++i)
    {
      expanded[i] = data_[i];
    }
    for (std::size_t i = index; i < size_; ++i)
    {
      expanded[i + 1] = data_[i];
    }

    delete[] data_;
    data_ = expanded;
    ++size_;
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    checkIndex(index);
    return get(index);
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    checkIndex(index);
    return get(index);
  }

  Shape& CompositeShape::get(std::size_t index) noexcept
  {
    return *data_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const noexcept
  {
    return *data_[index];
  }

  Shape& CompositeShape::first()
  {
    return at(0);
  }

  const Shape& CompositeShape::first() const
  {
    return at(0);
  }

  Shape& CompositeShape::last()
  {
    return at(empty() ? 0 : size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(empty() ? 0 : size_ - 1);
  }

  void CompositeShape::remove(std::size_t index)
  {
    checkIndex(index);
    erase(index);
  }

  void CompositeShape::dropFirst() noexcept
  {
    if (!empty())
    {
      erase(0);
    }
  }

  void CompositeShape::dropLast() noexcept
  {
    if (!empty())
    {
      erase(size_ - 1);
    }
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete data_[i];
    }
    delete[] data_;
    data_ = nullptr;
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

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
  }

  void CompositeShape::checkIndex(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("shape index out of range");
    }
  }

  void CompositeShape::erase(std::size_t index) noexcept
  {
    delete data_[index];
    --size_;
    for (; index < size_; ++index)
    {
      data_[index] = data_[index + 1];
    }
    if (empty())
    {
      clear();
    }
  }
}
