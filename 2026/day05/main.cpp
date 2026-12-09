#include <algorithm>
#include <cstdint>
#include <iostream>
#include <limits>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "common/input.hpp"

enum class Operation {
  append,
  multiply,
  divide,
  replace,
  octal,
  backspace,
};

struct Button {
  Operation operation;
  std::uint64_t first = 0;
  std::uint64_t second = 0;
};

std::uint64_t parse_number(const std::string& value) {
  if (value.empty()) {
    throw std::invalid_argument("Button argument cannot be empty");
  }

  std::uint64_t number = 0;
  for (const char digit : value) {
    if (digit < '0' || digit > '9') {
      throw std::invalid_argument("Button argument must contain only digits");
    }

    const auto numeric_digit = static_cast<std::uint64_t>(digit - '0');
    if (number > (std::numeric_limits<std::uint64_t>::max() - numeric_digit) / 10) {
      throw std::overflow_error("Button argument is too large");
    }
    number = number * 10 + numeric_digit;
  }
  return number;
}

std::vector<Button> prepare_inputs(const std::vector<std::string>& input) {
  std::vector<Button> buttons;

  for (const auto& line : input) {
    std::size_t pos = 0;
    while ((pos = line.find('[', pos)) != std::string::npos) {
      const std::size_t close = line.find(']', pos + 1);
      if (close == std::string::npos) {
        throw std::invalid_argument("Button is missing a closing bracket");
      }

      const std::string content = line.substr(pos + 1, close - pos - 1);
      if (content.empty()) {
        throw std::invalid_argument("Button cannot be empty");
      }

      if (content == "oct") {
        buttons.push_back({Operation::octal});
      } else if (content == "bksp") {
        buttons.push_back({Operation::backspace});
      } else if (content.front() == '*') {
        buttons.push_back({Operation::multiply, parse_number(content.substr(1))});
      } else if (content.front() == '/') {
        const auto divisor = parse_number(content.substr(1));
        if (divisor == 0) {
          throw std::invalid_argument("Division button cannot have a zero divisor");
        }
        buttons.push_back({Operation::divide, divisor});
      } else if (const std::size_t arrow = content.find("->"); arrow != std::string::npos) {
        const auto from = parse_number(content.substr(0, arrow));
        const auto to = parse_number(content.substr(arrow + 2));
        if (from > 9 || to > 9) {
          throw std::invalid_argument("Replacement button arguments must be digits");
        }
        buttons.push_back({Operation::replace, from, to});
      } else {
        buttons.push_back({Operation::append, parse_number(content)});
      }

      pos = close + 1;
    }
  }

  return buttons;
}

std::uint64_t append_value(std::uint64_t value, std::uint64_t suffix) {
  if (value == 0) {
    return suffix;
  }

  std::uint64_t scale = 10;
  for (auto remaining = suffix; remaining >= 10; remaining /= 10) {
    if (scale > std::numeric_limits<std::uint64_t>::max() / 10) {
      throw std::overflow_error("Displayed value overflowed while appending");
    }
    scale *= 10;
  }

  if (value > (std::numeric_limits<std::uint64_t>::max() - suffix) / scale) {
    throw std::overflow_error("Displayed value overflowed while appending");
  }
  return value * scale + suffix;
}

std::uint64_t replace_digits(std::uint64_t value, std::uint64_t from, std::uint64_t to) {
  std::string digits = std::to_string(value);
  for (char& digit : digits) {
    if (digit == static_cast<char>('0' + from)) {
      digit = static_cast<char>('0' + to);
    }
  }
  return parse_number(digits);
}

std::uint64_t to_octal_digits(std::uint64_t value) {
  if (value == 0) {
    return 0;
  }

  std::vector<unsigned int> digits;
  while (value > 0) {
    digits.push_back(static_cast<unsigned int>(value % 8));
    value /= 8;
  }
  std::reverse(digits.begin(), digits.end());

  std::uint64_t result = 0;
  for (const auto digit : digits) {
    if (result > (std::numeric_limits<std::uint64_t>::max() - digit) / 10) {
      throw std::overflow_error("Displayed value overflowed while converting to octal");
    }
    result = result * 10 + digit;
  }
  return result;
}

std::uint64_t press_button(std::uint64_t value, const Button& button) {
  switch (button.operation) {
    case Operation::append:
      return append_value(value, button.first);
    case Operation::multiply:
      if (button.first != 0 && value > std::numeric_limits<std::uint64_t>::max() / button.first) {
        throw std::overflow_error("Displayed value overflowed while multiplying");
      }
      return value * button.first;
    case Operation::divide:
      return value / button.first;
    case Operation::replace:
      return replace_digits(value, button.first, button.second);
    case Operation::octal:
      return to_octal_digits(value);
    case Operation::backspace:
      return value / 10;
  }
  throw std::logic_error("Unknown button operation");
}

std::uint64_t part1(const std::vector<Button>& buttons) {
  std::set<std::uint64_t> reachable{0};
  std::set<std::uint64_t> current{0};

  for (int presses = 0; presses < 3; ++presses) {
    std::set<std::uint64_t> next;
    for (const auto value : current) {
      for (const auto& button : buttons) {
        next.insert(press_button(value, button));
      }
    }
    reachable.insert(next.begin(), next.end());
    current = std::move(next);
  }

  std::uint64_t sum = 0;
  for (const auto value : reachable) {
    if (sum > std::numeric_limits<std::uint64_t>::max() - value) {
      throw std::overflow_error("Sum of reachable values overflowed");
    }
    sum += value;
  }
  return sum;
}

std::uint64_t press_with_limit(std::uint64_t value, const Button &button){
  const auto result = press_button(value, button);
  return result > 9999 ? value : result;
}

std::uint64_t part2(const std::vector<Button>& buttons) {
  std::set<std::uint64_t> reachable{0};
  std::set<std::uint64_t> current{0};

  while(!current.empty()) {
    std::set<std::uint64_t> next;
    for (const auto value : current) {
      for (const auto& button : buttons) {
        const auto result = press_with_limit(value, button);
        if (reachable.insert(result).second) {
          next.insert(result);
        }
      }
    }
    current = std::move(next);
  }

  std::uint64_t sum = 0;
  for (const auto value : reachable) {
    if (sum > std::numeric_limits<std::uint64_t>::max() - value) {
      throw std::overflow_error("Sum of reachable values overflowed");
    }
    sum += value;
  }
  return sum;
}

int main() {
  const auto input = read_lines("input.txt");
  const auto buttons = prepare_inputs(input);
  std::cout << part1(buttons) << '\n';
  std::cout << part2(buttons) << '\n';
}