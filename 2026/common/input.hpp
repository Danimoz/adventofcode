#pragma once
#include <fstream>
#include <string>
#include <vector>

inline std::vector<std::string> read_lines(const std::string& path){
  std::ifstream input(path);
  if (!input) {
    throw std::runtime_error("Failed to open file");
  }
  std::vector<std::string> lines;
  std::string line;

  while (std::getline(input, line)) {
    lines.emplace_back(line);
  }

  return lines;
}