#include <iostream>
#include <string>
#include <vector>
#include "common/input.hpp"

int totalMinimumInstructions(const std::vector<std::string> &input) {
  std::size_t totalInstructions = 0;

  for (const std::string &line : input) {
    for (std::size_t p = 1; p <= line.size(); ++p ){
      std::vector<char> slots(p, '?');
      bool valid = true;

      for (std::size_t i = 0; i < line.size(); ++i) {
        const char color = line[i];
        if (color == '?') {
          continue;
        }

        char &slot = slots[i % p];
        if (slot != '?' && slot != color) {
          valid = false;
          break;
        }
        slot = color;
      }

      if (valid) {
        totalInstructions += p;
        break;
      }
    }
  }
  return totalInstructions;
}


int part2(const std::vector<std::string>& input) {
  std::string processedString = "";

  for (const std::string &line : input) {
    processedString += line;
  }
  
  return totalMinimumInstructions({processedString});
}

int main() {
  const auto input = read_lines("input.txt");

  std::cout << totalMinimumInstructions(input) << '\n';
  std::cout << part2(input) << '\n';
}
