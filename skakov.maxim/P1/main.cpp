#include <iostream>
#include <limits>

namespace skakov {
  const int input_error_code = 1;
  const int second_max_error_code = 2;

  bool isSignChanged(int prev, int current)
  {
    return (prev > 0) != (current > 0);
  }

  bool isSecondMaxDefined(unsigned long long n)
  {
    return n >= 2;
  }

  void subMax(int value, int& prev_max, int& current_max)
  {
    if (value > current_max) {
      prev_max = current_max;
      current_max = value;
    } else if (value > prev_max) {
      prev_max = value;
    }
  }

  void sgnChg(int prev, int current, unsigned long long& count)
  {
    if (isSignChanged(prev, current)) {
      ++count;
    }
  }
}

int main()
{
  int prev = 0, current = 0;
  const int min_int = std::numeric_limits< int >::min();
  int prev_max = min_int, current_max = min_int;
  unsigned long long count = 0;
  unsigned long long n = 0;

  while (std::cin >> current && current != 0) {
    skakov::subMax(current, prev_max, current_max);
    if (n > 0) {
      skakov::sgnChg(prev, current, count);
    }
    prev = current;
    ++n;
  }

  if (!std::cin) {
    std::cerr << "Error: input is not a valid sequence\n";
    return skakov::input_error_code;
  }

  int exitcode = 0;
  if (skakov::isSecondMaxDefined(n)) {
    std::cout << prev_max << '\n';
  } else {
    std::cerr << "Error: cannot calculate second maximum\n";
    exitcode = skakov::second_max_error_code;
  }
  std::cout << count << '\n';
  return exitcode;
}
