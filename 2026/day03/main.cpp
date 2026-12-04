#include <iostream>
#include "common/input.hpp"

int part1(const std::vector<std::string>& input) {
  int sum = 0;

  for (int i = 0; i < input.size(); ++i) {
    for (int j = 0; j < input[i].size(); ++j) {
      if (input[i][j] == '#'){
        for (int d = 1; d < input[i].size() and d < input.size(); ++d) {
          if ((j + d < input[i].size() && input[i][j + d] == '#') && (i + d < input.size() && input[i + d][j] == '#') && (i + d < input.size() && j + d < input[i].size() && input[i + d][j + d] == '#')) {
            ++sum;
          }
        }
      }
    }
  }

  return sum;
}

int part2(const std::vector<std::string>& input) {
  int sum = 0;
  const int rows = static_cast<int>(input.size());
  const int cols = rows == 0 ? 0 : static_cast<int>(input[0].size());

  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      for (int d = 1; i + d < rows && j + d < cols; ++d) {
        for (int k = 0; k < d; ++k) {
          const int topRow = i;
          const int topCol = j + k;
          const int rightRow = i + k;
          const int rightCol = j + d;
          const int bottomRow = i + d;
          const int bottomCol = j + d - k;
          const int leftRow = i + d - k;
          const int leftCol = j;

          if (input[topRow][topCol] == '#' &&
              input[rightRow][rightCol] == '#' &&
              input[bottomRow][bottomCol] == '#' &&
              input[leftRow][leftCol] == '#') {
            ++sum;
          }
        }
      }
    }
  }
  return sum;
}

int main() {
  const auto input = read_lines("input.txt");
  std::cout << part1(input) << std::endl;
  std::cout << part2(input) << std::endl;
}