#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>

namespace drugov
{
  const std::size_t max_matrix_size = 10000;
  const int expected_args = 4;
  const int mode_invalid = 0;
  const int mode_fixed = 1;
  const int mode_dynamic = 2;
  const int error_args = 1;
  const int error_matrix = 2;

  int parseMode(const char *str)
  {
    if (str[0] == '1' and str[1] == '\0')
    {
      return mode_fixed;
    }
    if (str[0] == '2' and str[1] == '\0')
    {
      return mode_dynamic;
    }
    return mode_invalid;
  }

  bool isLowerTriangular(const int *matrix, std::size_t rows, std::size_t cols)
  {
    if (rows == 0 or cols == 0 or rows != cols)
    {
      return false;
    }
    for (std::size_t r = 0; r < rows; ++r)
    {
      for (std::size_t c = r + 1; c < cols; ++c)
      {
        if (matrix[r * cols + c] != 0)
        {
          return false;
        }
      }
    }
    return true;
  }

  void increaseSpiral(int *matrix, std::size_t rows, std::size_t cols)
  {
    std::size_t top = 0;
    std::size_t bottom = rows;
    std::size_t left = 0;
    std::size_t right = cols;
    int current_inc = 1;

    while (left < right and top < bottom)
    {
      for (std::size_t c = left; c < right; ++c)
      {
        matrix[(bottom - 1) * cols + c] += current_inc;
        current_inc++;
      }
      bottom--;

      for (std::size_t r = bottom; r > top; --r)
      {
        matrix[(r - 1) * cols + (right - 1)] += current_inc;
        current_inc++;
      }
      right--;

      if (top < bottom)
      {
        for (std::size_t c = right; c > left; --c)
        {
          matrix[top * cols + (c - 1)] += current_inc;
          current_inc++;
        }
        top++;
      }

      if (left < right)
      {
        for (std::size_t r = top; r < bottom; ++r)
        {
          matrix[r * cols + left] += current_inc;
          current_inc++;
        }
        left++;
      }
    }
  }

  bool solve(std::istream &input, std::ostream &output, int *matrix, std::size_t rows, std::size_t cols)
  {
    for (std::size_t i = 0; i < rows * cols; ++i)
    {
      if (!(input >> matrix[i]))
      {
        return false;
      }
    }

    const bool is_lower_triangular = isLowerTriangular(matrix, rows, cols);
    increaseSpiral(matrix, rows, cols);

    output << rows << " " << cols;
    for (std::size_t i = 0; i < rows * cols; ++i)
    {
      output << " " << matrix[i];
    }
    output << "\n";

    if (is_lower_triangular)
    {
      output << "true\n";
    }
    else
    {
      output << "false\n";
    }
    return output.good();
  }

  bool runFixed(std::istream &input, std::ostream &output)
  {
    std::size_t rows = 0;
    std::size_t cols = 0;
    if (!(input >> rows >> cols))
    {
      return false;
    }
    if (cols != 0 and rows > max_matrix_size / cols)
    {
      return false;
    }

    int matrix[max_matrix_size];
    return solve(input, output, matrix, rows, cols);
  }

  bool runDynamic(std::istream &input, std::ostream &output)
  {
    std::size_t rows = 0;
    std::size_t cols = 0;
    if (!(input >> rows >> cols))
    {
      return false;
    }

    int *const matrix = new int[rows * cols];
    const bool result = solve(input, output, matrix, rows, cols);
    delete[] matrix;
    return result;
  }
}

int main(int argc, char **argv)
{
  if (argc != drugov::expected_args)
  {
    std::cerr << "wrong number of arguments\n";
    return drugov::error_args;
  }

  const int mode = drugov::parseMode(argv[1]);
  if (mode == drugov::mode_invalid)
  {
    std::cerr << "first argument must be 1 or 2\n";
    return drugov::error_args;
  }

  std::ifstream input_file(argv[2]);
  if (!input_file)
  {
    std::cerr << "cannot open input file\n";
    return drugov::error_args;
  }

  std::ofstream output_file(argv[3]);
  if (!output_file)
  {
    std::cerr << "cannot open output file\n";
    return drugov::error_args;
  }

  bool result = false;
  try
  {
    if (mode == drugov::mode_fixed)
    {
      result = drugov::runFixed(input_file, output_file);
    }
    else
    {
      result = drugov::runDynamic(input_file, output_file);
    }
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << "\n";
    return drugov::error_matrix;
  }

  if (!result)
  {
    std::cerr << "invalid matrix\n";
    return drugov::error_matrix;
  }
  return 0;
}
