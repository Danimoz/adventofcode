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

inline std::string readFileIntoString(const std::string &filename)
{
  std::ifstream in(filename, std::ios::in | std::ios::binary);
  if (!in)
    throw std::runtime_error("Could not open file: " + filename);

  // seekg/tellg ask the OS for the file size
  in.seekg(0, std::ios::end);
  std::size_t size = static_cast<std::size_t>(in.tellg());
  in.seekg(0, std::ios::beg);

  std::string result;
  // this allocates exactly the amount of memory we need, so subsequent copy never triggers reallocation
  result.resize(size);

  // read directly from the file's buffer into the string's memory
  result.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
  while (!result.empty() && (result.back() == '\r' || result.back() == '\n')) {
    result.pop_back();
  }
  return result;
}

inline std::vector<std::string> splitString(const std::string_view &str, const std::string &delimiter){
  std::vector<std::string> tokens;
  size_t start = 0;

  while (true){
    size_t pos = str.find(delimiter, start);
    if (pos == std::string_view::npos){
      tokens.emplace_back(str.substr(start));
      break;
    }
    tokens.emplace_back(str.substr(start, pos - start));
    start = pos + delimiter.length();
  }

  return tokens;
}