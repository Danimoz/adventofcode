#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <utility>
#include "../2026/common/input.hpp"

int main(int argc, char* argv[]) {
  if (argc < 1) throw std::runtime_error("Missing executable path");
  auto fixture = std::filesystem::path(argv[0]).replace_extension(".fixture");
  if (std::filesystem::exists(fixture)) {
    throw std::runtime_error("Input test fixture already exists");
  }

  const std::pair<std::string, std::string> cases[] = {
      {"", ""},
      {"roy", "roy"},
      {"roy\n", "roy"},
      {"roy\r\n", "roy"},
      {"roy\r", "roy"},
      {"roy\r\n\n", "roy"},
      {"\r\n", ""},
      {"r\noy\r\n", "r\noy"},
      {"roy \n", "roy "},
  };
  for (const auto& [contents, expected] : cases) {
    {
      std::ofstream out(fixture, std::ios::binary);
      if (!out || !(out << contents)) throw std::runtime_error("Failed to write fixture");
    }
    if (readFileIntoString(fixture.string()) != expected) {
      throw std::runtime_error("Unexpected input after trimming line endings");
    }
  }
  std::filesystem::remove(fixture);
}
