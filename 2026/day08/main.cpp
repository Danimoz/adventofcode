#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include "common/input.hpp"

struct Password {
  long long start = 0;
  int length = 0;
  std::string seed;
};

Password prepareInput(const std::vector<std::string>& input){
  Password password;
  for (size_t i = 0; i < input.size(); i++){
    auto parts = splitString(input[i], ": ");
    if (parts.size() < 2) continue;
    if (i == 0) {
      password.seed = parts[1];
    } else if (i == 1) {
      password.start = std::stoll(parts[1]);
    } else if (i == 2) {
      password.length = std::stoi(parts[1]);
    }
  }

  return password;
}

long long triangularNumber(long long n) {
  long long a;
  long long b;
  if (n % 2 == 0) {
    a = n / 2;
    b = n + 1;
  } else {
    a = n;
    b = n / 2 + 1;
  }
  return a * b;
}

bool triangularAtLeast(long long n, long long value) {
  long long a;
  long long b;
  if (n % 2 == 0) {
    a = n / 2;
    b = n + 1;
  } else {
    a = n;
    b = n / 2 + 1;
  }

  const long long requiredFactor = value / b + (value % b != 0);
  return a >= requiredFactor;
}

char characterAt(const std::string& seed, long long position) {
  const long long seedLength = static_cast<long long>(seed.size());

  while (position > seedLength) {
    const long long needed = position - seedLength;
    long long low = 1;
    long long high = needed;

    while (low < high) {
      const long long middle = low + (high - low) / 2;
      if (triangularAtLeast(middle, needed)) {
        high = middle;
      } else {
        low = middle + 1;
      }
    }

    const long long step = low;
    const long long previousLength = seedLength + triangularNumber(step - 1);
    const long long offset = position - previousLength;
    position = 2 * step - offset;
  }

  return seed[static_cast<std::size_t>(position - 1)];
}

std::string getPassword(const Password& password, long long startOffset = 0) {
  if (password.start < 1 || password.length < 0 || startOffset < 0) {
    throw std::invalid_argument("Password start, length, or offset is invalid");
  }
  if (password.seed.size() < 2) {
    throw std::invalid_argument("Seed must contain at least two characters");
  }
  if (password.start > std::numeric_limits<long long>::max() - startOffset) {
    throw std::out_of_range("Password start exceeds the supported range");
  }

  long long position = password.start + startOffset;
  std::string result;
  result.reserve(static_cast<std::size_t>(password.length));

  for (int i = 0; i < password.length; ++i) {
    result += characterAt(password.seed, position);
    if (i + 1 < password.length) {
      if (position == std::numeric_limits<long long>::max()) {
        throw std::out_of_range("Password range exceeds the supported range");
      }
      ++position;
    }
  }

  return result;
}

int main(){
  const auto input = read_lines("input.txt");
  const auto password = prepareInput(input);
  const auto result = getPassword(password);
  const auto result2 = getPassword(password, 100000000000000LL);
  std::cout << result << std::endl;
  std::cout << result2 << std::endl;
}