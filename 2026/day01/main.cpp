#include <string>
#include <iostream>
#include <unordered_map>
#include "common/input.hpp"
#include "algorithms/topK.hpp"


int main() {
  auto input = read_lines("input.txt");

  std::unordered_map<int, int> frequency;
  for (const auto& line : input) {
    int value = std::stoi(line);
    frequency[value]++;
  }

  std::vector<std::pair<int, int>> entries;
  for (const auto& [value, count]: frequency){
    entries.push_back({count, value});
  }

  long long p1 = 1;
  for (const auto& [count, value] : topK(entries, 3)) {
    p1 *= value;
  }

  long long p2 = 1;
  for (const auto& [count, value] : bottomK(entries, 3)) {
    p2 *= value;
  }

  std::cout << "Part 1: " << p1 << '\n';
  std::cout << "Part 2: " << p2 << '\n';
}