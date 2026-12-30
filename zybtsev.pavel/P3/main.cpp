#include <iostream>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <cstddef>
#include <new>

namespace zybtsev
{
  constexpr int exit_ok = 0;
  constexpr int exit_invalid_input = 1;
  constexpr int exit_overflow = 2;
  constexpr int exit_overexc = 3;

  constexpr int expected_argc = 4;
  constexpr int stack_mode = 1;
  constexpr int heap_mode = 2;

  constexpr size_t max_matrix_size = 10000000;
  constexpr size_t stack_size = 10000;

  long long minAntiDiagonalSum(const long long* a, size_t rows, size_t cols)
  {
    if (rows == 0 || cols == 0)
    {
      return 0;
    }
    long long best = std::numeric_limits< long long >::max();
    for (size_t s = 0; s <= rows + cols - 2; s++)
    {
      long long sum = 0;
      bool has = false;
      for (size_t i = 0; i < rows; i++)
      {
        const long long j = static_cast< long long >(s) - static_cast< long long >(i);
        if (j >= 0 && static_cast< size_t >(j) < cols)
        {
          sum += a[i * cols + static_cast< size_t >(j)];
          has = true;
        }
      }
      if (has && sum < best)
      {
        best = sum;
      }
    }
    return best == std::numeric_limits< long long >::max() ? 0 : best;
  }

  void spiralProcess(long long* matrix, bool* visited, size_t rows, size_t cols, size_t total)
  {
    if (total == 0)
    {
      return;
    }
    for (size_t i = 0; i < total; i++)
    {
      visited[i] = false;
    }
    const int dr[4] = {-1, 0, 1, 0};
    const int dc[4] = {0, 1, 0, -1};
    long long r = static_cast< long long >(rows) - 1, c = 0;
    int dir = 0;
    matrix[static_cast< size_t >(r) * cols + static_cast< size_t >(c)] -= 1;
    visited[static_cast< size_t >(r) * cols + static_cast< size_t >(c)] = true;
    size_t count = 1;
    long long dec = 2;
    while (count < total)
    {
      const long long nr = r + dr[dir];
      const long long nc = c + dc[dir];
      bool moved = false;
      if (nr >= 0 && static_cast< size_t >(nr) < rows && nc >= 0 && static_cast< size_t >(nc) < cols
          && !visited[static_cast< size_t >(nr) * cols + static_cast< size_t >(nc)])
      {
        r = nr;
        c = nc;
        moved = true;
      }
      else
      {
        dir = (dir + 1) % 4;
        const long long next_r = r + dr[dir];
        const long long next_c = c + dc[dir];
        if (next_r >= 0 && static_cast< size_t >(next_r) < rows && next_c >= 0 && static_cast< size_t >(next_c) < cols
            && !visited[static_cast< size_t >(next_r) * cols + static_cast< size_t >(next_c)])
        {
          r = next_r;
          c = next_c;
          moved = true;
        }
      }
      if (!moved)
      {
        break;
      }
      matrix[static_cast< size_t >(r) * cols + static_cast< size_t >(c)] -= dec;
      visited[static_cast< size_t >(r) * cols + static_cast< size_t >(c)] = true;
      count++;
      dec++;
    }
  }

  bool readMatrix(std::ifstream& fin, long long* matrix, size_t total)
  {
    if (total == 0)
    {
      return true;
    }
    if (matrix == nullptr)
    {
      return false;
    }
    for (size_t i = 0; i < total; i++)
    {
      if (!(fin >> matrix[i]))
      {
        return false;
      }
    }
    return true;
  }
}

int main(int argc, char* argv[])
{
  try
  {
    if (argc != zybtsev::expected_argc)
    {
      return zybtsev::exit_invalid_input;
    }
    const char* const num_str = argv[1];
    if (!((num_str[0] == '1' || num_str[0] == '2') && num_str[1] == '\0'))
    {
      return zybtsev::exit_invalid_input;
    }
    const int num = num_str[0] - '0';
    std::ifstream fin(argv[2]);
    if (!fin)
    {
      return zybtsev::exit_invalid_input;
    }
    long long input_rows = 0, input_cols = 0;
    if (!(fin >> input_rows >> input_cols))
    {
      return zybtsev::exit_invalid_input;
    }
    if (input_rows < 0 || input_cols < 0)
    {
      return zybtsev::exit_invalid_input;
    }
    const size_t rows = static_cast< size_t >(input_rows);
    const size_t cols = static_cast< size_t >(input_cols);
    if (rows > 0 && cols > zybtsev::max_matrix_size / rows)
    {
      return zybtsev::exit_overflow;
    }
    const size_t total = rows * cols;
    if (num == zybtsev::stack_mode && total > zybtsev::stack_size)
    {
      return zybtsev::exit_overflow;
    }

    auto process = [&](long long* matrix, bool* visited) -> int
    {
      if (!zybtsev::readMatrix(fin, matrix, total))
      {
        return zybtsev::exit_invalid_input;
      }
      const long long min_sum = zybtsev::minAntiDiagonalSum(matrix, rows, cols);
      zybtsev::spiralProcess(matrix, visited, rows, cols, total);
      std::ofstream fout(argv[3]);
      if (!fout)
      {
        return zybtsev::exit_invalid_input;
      }
      fout << rows << " " << cols;
      for (size_t i = 0; i < total; i++)
      {
        fout << " " << matrix[i];
      }
      fout << "\n";
      fout << min_sum << "\n";
      if (!fout)
      {
        return zybtsev::exit_invalid_input;
      }
      return zybtsev::exit_ok;
    };

    if (num == zybtsev::stack_mode)
    {
      long long stack_matrix[zybtsev::stack_size];
      bool stack_visited[zybtsev::stack_size];
      return process(stack_matrix, stack_visited);
    }
    else if (num == zybtsev::heap_mode)
    {
      const size_t n = (total > 0) ? total : 1;
      long long* const matrix = new long long[n];
      bool* visited = nullptr;
      try
      {
        visited = new bool[n];
      }
      catch (...)
      {
        delete[] matrix;
        throw;
      }

      int result = zybtsev::exit_ok;
      try
      {
        result = process(matrix, visited);
      }
      catch (...)
      {
        delete[] visited;
        delete[] matrix;
        throw;
      }
      delete[] visited;
      delete[] matrix;
      return result;
    }
    return zybtsev::exit_invalid_input;
  }
  catch (const std::bad_alloc&)
  {
    return zybtsev::exit_overflow;
  }
  catch (...)
  {
    return zybtsev::exit_overexc;
  }
}
