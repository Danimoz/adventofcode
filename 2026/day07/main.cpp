#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "common/input.hpp"

struct Direction {
  std::string location;
  std::string directionText;
  std::optional<std::pair<int, int>> coordinates;
  std::optional<std::pair<int32_t, int32_t>> fromPair;
  std::optional<std::string> distanceFrom;
  std::optional<std::pair<std::string, std::string>> distanceBetween;
};



std::vector<Direction> parseDirections(const std::vector<std::string>& input) {
  std::vector<Direction> directions;
  for (const auto& line : input) {
    Direction direction;
    if (line.find("from") != std::string::npos) {
      size_t isPos = line.find("is");
      size_t commaPos = line.find(",");
      size_t fromPos = line.find("from");
      if (isPos != std::string::npos && commaPos != std::string::npos && fromPos != std::string::npos) {
        int32_t x = std::stoi(line.substr(isPos + 3, commaPos - (isPos + 3)));
        int32_t y = std::stoi(line.substr(commaPos + 1, fromPos - (commaPos + 1)));
        direction.location = line.substr(0, isPos - 1);
        direction.fromPair = std::make_pair(x, y);
        direction.directionText = "from";
        direction.distanceFrom = line.substr(fromPos + 5);
      }
      directions.push_back(direction);
    } else if (line.find("between") != std::string::npos) {
      size_t betweenPos = line.find("between");
      size_t isPos = line.find("is");
      size_t andPos = line.find(" and ", betweenPos);
      if (betweenPos != std::string::npos && andPos != std::string::npos) {
        std::string firstLocation = line.substr(betweenPos + 8, andPos - (betweenPos + 8));
        std::string secondLocation = line.substr(andPos + 5);
        direction.location = line.substr(0, isPos - 1);
        direction.directionText = "between";
        direction.distanceBetween = std::make_pair(firstLocation, secondLocation);
      }
      directions.push_back(direction);
    } else {
      size_t atPos = line.find("at");
      size_t isPos = line.find("is");
      size_t commaPos = line.find(",", atPos);
      if (atPos != std::string::npos && isPos != std::string::npos && commaPos != std::string::npos) {
        direction.location = line.substr(0, isPos - 1);
        direction.directionText = "at";
        direction.coordinates = std::make_pair(
          std::stoi(line.substr(atPos + 3, commaPos - (atPos + 3))),
          std::stoi(line.substr(commaPos + 1))
        );
      }
      directions.push_back(direction);
    }
  }
  return directions;
}


std::pair<int32_t, int32_t> getDistances(const std::unordered_map<std::string, Direction>& directionMap, const std::string& startLocation) {
  Direction beginningLocation = directionMap.at(startLocation);
  if (beginningLocation.directionText == "at"){
    if (!beginningLocation.coordinates.has_value()) {
      throw std::runtime_error("Invalid 'at' direction: missing coordinates");
    }
    return beginningLocation.coordinates.value();
  }

  if (beginningLocation.directionText == "from") {
    if (!beginningLocation.fromPair.has_value() || !beginningLocation.distanceFrom.has_value())  {
      throw std::runtime_error("Invalid 'from' direction: missing fromPair and distanceFrom");
    }
    const auto [x, y] = beginningLocation.fromPair.value();
    const auto [dx, dy] = getDistances(directionMap, beginningLocation.distanceFrom.value());
    return std::make_pair(x + dx, y + dy);
  }

  if (beginningLocation.directionText == "between") {
    if (!beginningLocation.distanceBetween.has_value()) {
      throw std::runtime_error("Invalid 'between' direction: missing distanceBetween");
    }
    const auto& [firstLocation, secondLocation] = beginningLocation.distanceBetween.value();
    const auto [x1, y1] = getDistances(directionMap, firstLocation);
    const auto [x2, y2] = getDistances(directionMap, secondLocation);
    return std::make_pair((x1 + x2) / 2, (y1 + y2) / 2);
  }

  throw std::runtime_error("Invalid direction text");
}


std::pair<int32_t, int32_t> part1(const std::vector<Direction>& directions) {
  std::unordered_map<std::string, Direction> directionMap;

  for (const auto& direction : directions) {
    directionMap[direction.location] = direction;
  }

  return getDistances(directionMap, "SHOVEL");
}

std::pair<std::int64_t, std::int64_t> part2(const std::vector<Direction>& directions) {
  std::unordered_map<std::string, std::vector<std::string>> relationships;
  const auto addRelationship = [&relationships](const std::string& first, const std::string& second) {
    auto& firstNeighbors = relationships[first];
    if (std::find(firstNeighbors.begin(), firstNeighbors.end(), second) == firstNeighbors.end()) {
      firstNeighbors.push_back(second);
    }

    auto& secondNeighbors = relationships[second];
    if (std::find(secondNeighbors.begin(), secondNeighbors.end(), first) == secondNeighbors.end()) {
      secondNeighbors.push_back(first);
    }
  };

  for (const auto& direction : directions) {
    relationships[direction.location];
    if (direction.distanceFrom.has_value()) {
      addRelationship(direction.location, direction.distanceFrom.value());
    } else if (direction.distanceBetween.has_value()) {
      const auto& [first, second] = direction.distanceBetween.value();
      addRelationship(direction.location, first);
      addRelationship(direction.location, second);
    }
  }

  std::unordered_set<std::string> relevantLocations{"X"};
  std::queue<std::string> pending;
  pending.push("X");
  while (!pending.empty()) {
    const std::string current = pending.front();
    pending.pop();
    const auto relationship = relationships.find(current);
    if (relationship == relationships.end()) {
      throw std::invalid_argument("No instructions reference location X");
    }

    for (const auto& related : relationship->second) {
      if (relevantLocations.insert(related).second) {
        pending.push(related);
      }
    }
  }

  std::vector<std::string> locations(relevantLocations.begin(), relevantLocations.end());
  std::sort(locations.begin(), locations.end());
  std::unordered_map<std::string, std::size_t> columnForLocation;
  for (std::size_t column = 0; column < locations.size(); ++column) {
    columnForLocation[locations[column]] = column;
  }

  const std::size_t variableCount = locations.size();
  std::vector<std::vector<long double>> equations;
  for (const auto& direction : directions) {
    if (relevantLocations.find(direction.location) == relevantLocations.end()) {
      continue;
    }

    std::vector<long double> equation(variableCount + 2, 0);
    const std::size_t locationColumn = columnForLocation.at(direction.location);
    if (direction.coordinates.has_value()) {
      equation[locationColumn] = 1;
      equation[variableCount] = direction.coordinates->first;
      equation[variableCount + 1] = direction.coordinates->second;
    } else if (direction.fromPair.has_value() && direction.distanceFrom.has_value()) {
      equation[locationColumn] += 1;
      equation[columnForLocation.at(direction.distanceFrom.value())] -= 1;
      equation[variableCount] = direction.fromPair->first;
      equation[variableCount + 1] = direction.fromPair->second;
    } else if (direction.distanceBetween.has_value()) {
      const auto& [first, second] = direction.distanceBetween.value();
      equation[locationColumn] += 2;
      equation[columnForLocation.at(first)] -= 1;
      equation[columnForLocation.at(second)] -= 1;
    } else {
      throw std::invalid_argument("Direction has no usable constraint");
    }
    equations.push_back(std::move(equation));
  }

  constexpr long double tolerance = 1e-12L;
  std::vector<std::size_t> pivotRowForColumn(variableCount, equations.size());
  std::size_t pivotRow = 0;
  for (std::size_t column = 0; column < variableCount && pivotRow < equations.size(); ++column) {
    std::size_t bestRow = pivotRow;
    for (std::size_t row = pivotRow + 1; row < equations.size(); ++row) {
      if (std::abs(equations[row][column]) > std::abs(equations[bestRow][column])) {
        bestRow = row;
      }
    }
    if (std::abs(equations[bestRow][column]) <= tolerance) {
      continue;
    }

    std::swap(equations[pivotRow], equations[bestRow]);
    const long double pivot = equations[pivotRow][column];
    for (std::size_t entry = column; entry < variableCount + 2; ++entry) {
      equations[pivotRow][entry] /= pivot;
    }

    for (std::size_t row = 0; row < equations.size(); ++row) {
      if (row == pivotRow) {
        continue;
      }
      const long double factor = equations[row][column];
      if (std::abs(factor) <= tolerance) {
        equations[row][column] = 0;
        continue;
      }
      for (std::size_t entry = column; entry < variableCount + 2; ++entry) {
        equations[row][entry] -= factor * equations[pivotRow][entry];
      }
    }

    pivotRowForColumn[column] = pivotRow;
    ++pivotRow;
  }

  for (std::size_t row = pivotRow; row < equations.size(); ++row) {
    bool hasVariable = false;
    for (std::size_t column = 0; column < variableCount; ++column) {
      hasVariable = hasVariable || std::abs(equations[row][column]) > tolerance;
    }
    if (!hasVariable &&
        (std::abs(equations[row][variableCount]) > tolerance ||
         std::abs(equations[row][variableCount + 1]) > tolerance)) {
      throw std::invalid_argument("Location instructions are inconsistent");
    }
  }

  const std::size_t xColumn = columnForLocation.at("X");
  const std::size_t xRow = pivotRowForColumn[xColumn];
  if (xRow == equations.size()) {
    throw std::invalid_argument("The X coordinate is not determined by the instructions");
  }
  for (std::size_t column = 0; column < variableCount; ++column) {
    if (column != xColumn && pivotRowForColumn[column] == equations.size() &&
        std::abs(equations[xRow][column]) > tolerance) {
      throw std::invalid_argument("The X coordinate is not uniquely determined");
    }
  }

  const long double x = equations[xRow][variableCount];
  const long double y = equations[xRow][variableCount + 1];
  const long double roundedX = std::round(x);
  const long double roundedY = std::round(y);
  if (std::abs(x - roundedX) > tolerance || std::abs(y - roundedY) > tolerance ||
      roundedX < std::numeric_limits<std::int64_t>::min() ||
      roundedX > std::numeric_limits<std::int64_t>::max() ||
      roundedY < std::numeric_limits<std::int64_t>::min() ||
      roundedY > std::numeric_limits<std::int64_t>::max()) {
    throw std::invalid_argument("The X coordinates are not integral int64 values");
  }

  return {static_cast<std::int64_t>(roundedX), static_cast<std::int64_t>(roundedY)};
}


int main() {
  const auto input = read_lines("input.txt");
  const auto directions = parseDirections(input);

  const auto result = part1(directions);
  const auto res2 = part2(directions);

  std::cout << "Part 1: " << result.first << ", " << result.second << std::endl;
  std::cout << "Part 2: " << res2.first << ", " << res2.second << std::endl;
}