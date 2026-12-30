#include "composite-shape.hpp"
#include <stdexcept>

sokolova::CompositeShape::CompositeShape(const CompositeShape &other)
{
  if (other.empty()) {
    return;
  }
  CompositeShape copy;
  copy.items_ = new Shape *[other.size_];
  for (std::size_t i = 0; i < other.size_; ++i) {
    copy.items_[i] = other.get(i).clone();
    ++copy.size_;
  }
  swap(copy);
}

sokolova::CompositeShape::CompositeShape(CompositeShape &&other) noexcept
{
  swap(other);
}

sokolova::CompositeShape::~CompositeShape() noexcept
{
  clear();
}

sokolova::CompositeShape &sokolova::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other) {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

sokolova::CompositeShape &sokolova::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other) {
    clear();
    swap(other);
  }
  return *this;
}

void sokolova::CompositeShape::preappend(const Shape &shape)
{
  add(0, shape);
}

void sokolova::CompositeShape::append(const Shape &shape)
{
  add(size_, shape);
}

void sokolova::CompositeShape::add(std::size_t index, const Shape &shape)
{
  if (index > size_) {
    throw std::out_of_range("Invalid insertion position");
  }
  Shape **const next = new Shape *[size_ + 1];
  try {
    next[index] = shape.clone();
  } catch (...) {
    delete[] next;
    throw;
  }
  for (std::size_t i = 0; i < index; ++i) {
    next[i] = items_[i];
  }
  for (std::size_t i = index; i < size_; ++i) {
    next[i + 1] = items_[i];
  }
  delete[] items_;
  items_ = next;
  ++size_;
}

sokolova::Shape &sokolova::CompositeShape::first()
{
  return at(0);
}

const sokolova::Shape &sokolova::CompositeShape::first() const
{
  return at(0);
}

sokolova::Shape &sokolova::CompositeShape::last()
{
  return get(lastIndex());
}

const sokolova::Shape &sokolova::CompositeShape::last() const
{
  return get(lastIndex());
}

sokolova::Shape &sokolova::CompositeShape::at(std::size_t index)
{
  checkIndex(index);
  return get(index);
}

const sokolova::Shape &sokolova::CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return get(index);
}

sokolova::Shape &sokolova::CompositeShape::get(std::size_t index) noexcept
{
  return *items_[index];
}

const sokolova::Shape &sokolova::CompositeShape::get(std::size_t index) const noexcept
{
  return *items_[index];
}

bool sokolova::CompositeShape::remove(std::size_t index) noexcept
{
  if (index >= size_) {
    return false;
  }
  delete items_[index];
  --size_;
  for (std::size_t i = index; i < size_; ++i) {
    items_[i] = items_[i + 1];
  }
  items_[size_] = nullptr;
  return true;
}

void sokolova::CompositeShape::dropFirst() noexcept
{
  remove(0);
}

void sokolova::CompositeShape::dropLast() noexcept
{
  if (!empty()) {
    remove(size_ - 1);
  }
}

void sokolova::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i) {
    delete items_[i];
  }
  delete[] items_;
  items_ = nullptr;
  size_ = 0;
}

std::size_t sokolova::CompositeShape::size() const noexcept
{
  return size_;
}

bool sokolova::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void sokolova::CompositeShape::swap(CompositeShape &other) noexcept
{
  Shape **const old_items = items_;
  const std::size_t old_size = size_;

  items_ = other.items_;
  size_ = other.size_;
  other.items_ = old_items;
  other.size_ = old_size;
}

void sokolova::CompositeShape::checkIndex(std::size_t index) const
{
  if (index >= size_) {
    throw std::out_of_range("Invalid shape index");
  }
}

std::size_t sokolova::CompositeShape::lastIndex() const
{
  if (empty()) {
    throw std::out_of_range("No shapes in the collection");
  }
  return size_ - 1;
}
