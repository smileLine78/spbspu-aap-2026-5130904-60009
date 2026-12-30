#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>

namespace aristov {
  constexpr int STATIC_MODE = 1;
  constexpr int DYNAMIC_MODE = 2;
  constexpr int ARGUMENT_COUNT = 4;
  constexpr int INPUT_FILE_INDEX = 2;
  constexpr int OUTPUT_FILE_INDEX = 3;
  constexpr int PROCESSING_ERROR = 2;
  constexpr int ERROR_EXIT_CODE = 1;
  constexpr std::size_t MAX_SIZE = 10000;

  long long findMinSumSdg(const int *const matrix, std::size_t rows, std::size_t cols)
  {
    long long min_sum = 0;
    bool has_diagonal = false;

    for (std::size_t start_col = 0; start_col < cols; ++start_col) {
      long long sum = 0;
      std::size_t r = 0;
      std::size_t c = start_col;

      while (r < rows && c < cols) {
        sum += matrix[r * cols + c];
        ++r;
        ++c;
      }

      if (!has_diagonal || sum < min_sum) {
        min_sum = sum;
        has_diagonal = true;
      }
    }

    for (std::size_t start_row = 1; start_row < rows; ++start_row) {
      long long sum = 0;
      std::size_t r = start_row;
      std::size_t c = 0;

      while (r < rows && c < cols) {
        sum += matrix[r * cols + c];
        ++r;
        ++c;
      }

      if (!has_diagonal || sum < min_sum) {
        min_sum = sum;
        has_diagonal = true;
      }
    }

    return min_sum;
  }

  std::size_t findNumColLsr(const int *const matrix, std::size_t rows, std::size_t cols)
  {
    std::size_t best_column = 0;
    std::size_t best_length = 0;

    for (std::size_t c = 0; c < cols; ++c) {
      std::size_t current_length = 1;

      if (rows > 0 && current_length > best_length) {
        best_length = current_length;
        best_column = c + 1;
      }

      for (std::size_t r = 1; r < rows; ++r) {
        if (matrix[r * cols + c] == matrix[(r - 1) * cols + c]) {
          ++current_length;
        } else {
          current_length = 1;
        }

        if (current_length > best_length) {
          best_length = current_length;
          best_column = c + 1;
        }
      }
    }

    return best_column;
  }

  bool processMatrix(std::istream &input, std::ostream &output, int *const matrix, std::size_t rows, std::size_t cols)
  {
    for (std::size_t i = 0; i < rows * cols; ++i) {
      if (!(input >> matrix[i])) {
        return false;
      }
    }

    output << findMinSumSdg(matrix, rows, cols) << '\n';
    output << findNumColLsr(matrix, rows, cols) << '\n';

    return output.good();
  }

  bool runStatic(std::istream &input, std::ostream &output, std::size_t rows, std::size_t cols)
  {
    const std::size_t size = rows * cols;

    if (size > MAX_SIZE) {
      return false;
    }

    int matrix[MAX_SIZE];
    return processMatrix(input, output, matrix, rows, cols);
  }

  bool runDynamic(std::istream &input, std::ostream &output, std::size_t rows, std::size_t cols)
  {
    const std::size_t size = rows * cols;
    int *const matrix = new int[size];

    const bool result = processMatrix(input, output, matrix, rows, cols);

    delete[] matrix;

    return result;
  }

  bool run(std::istream &input, std::ostream &output, int mode)
  {
    long long rows_input = 0;
    long long cols_input = 0;

    if (!(input >> rows_input >> cols_input) || rows_input < 0 || cols_input < 0) {
      return false;
    }

    const std::size_t rows = static_cast< std::size_t >(rows_input);
    const std::size_t cols = static_cast< std::size_t >(cols_input);

    if (cols != 0 && rows > std::numeric_limits< std::size_t >::max() / cols) {
      return false;
    }

    if (mode == STATIC_MODE) {
      return runStatic(input, output, rows, cols);
    }

    if (mode == DYNAMIC_MODE) {
      return runDynamic(input, output, rows, cols);
    }

    return false;
  }
}

int main(int argc, char *argv[])
{
  if (argc != aristov::ARGUMENT_COUNT) {
    std::cerr << "Error: expected 3 arguments\n";
    return aristov::ERROR_EXIT_CODE;
  }

  int mode = 0;
  if (argv[1][0] == '1' && argv[1][1] == '\0') {
    mode = aristov::STATIC_MODE;
  } else if (argv[1][0] == '2' && argv[1][1] == '\0') {
    mode = aristov::DYNAMIC_MODE;
  } else {
    std::cerr << "Error: mode must be 1 or 2\n";
    return aristov::ERROR_EXIT_CODE;
  }

  std::ifstream input(argv[aristov::INPUT_FILE_INDEX]);

  if (!input) {
    std::cerr << "Error cannot open input file\n";
    return aristov::ERROR_EXIT_CODE;
  }

  std::ofstream output(argv[aristov::OUTPUT_FILE_INDEX]);
  if (!output) {
    std::cerr << "Error: cannot open output file\n";
    return aristov::ERROR_EXIT_CODE;
  }

  if (!aristov::run(input, output, mode)) {
    std::cerr << "Error: invalid matrix or processing failed\n";
    return aristov::PROCESSING_ERROR;
  }

  return 0;
}
