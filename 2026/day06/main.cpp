#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <common/input.hpp>

std::unordered_map<int, std::vector<int>> buildAdjacencyList(const std::vector<std::string>& input) {
  std::unordered_map<int, std::vector<int>> adjacencyList;
  const auto addConnection = [&adjacencyList](int light, int neighbor) {
    auto& neighbors = adjacencyList[light];
    if (std::find(neighbors.begin(), neighbors.end(), neighbor) == neighbors.end()) {
      neighbors.push_back(neighbor);
    }
  };

  for (const auto& line : input) {
    std::vector<std::string> parts = splitString(line, "-");
    const int light = std::stoi(parts[0]);
    for (const auto& neighbor : splitString(parts[1], ",")) {
      const int neighborId = std::stoi(neighbor);
      addConnection(light, neighborId);
      addConnection(neighborId, light);
    }
  }
  return adjacencyList;
}

int part1(const std::unordered_map<int, std::vector<int>>& adjacencyList) {
  std::unordered_map<int, int> distances;
  std::queue<int> q;

  for (const auto& [light, neighbors] : adjacencyList) {
    if (neighbors.size() < 4) {
      distances[light] = 0;
      q.push(light);
    }
  }

  if (q.empty()) {
    throw std::invalid_argument("No border lights found");
  }

  int middleLight = -1;
  int maxDistance = -1;
  while (!q.empty()) {
    const int current = q.front();
    q.pop();
    const int currentDistance = distances.at(current);

    if (currentDistance > maxDistance) {
      maxDistance = currentDistance;
      middleLight = current;
    }

    for (const int neighbor : adjacencyList.at(current)) {
      if (distances.find(neighbor) == distances.end()) {
        distances[neighbor] = currentDistance + 1;
        q.push(neighbor);
      }
    }
  }

  if (distances.size() != adjacencyList.size()) {
    throw std::invalid_argument("The light grid is disconnected");
  }
  return middleLight;
}

struct GridCoordinate {
  int row;
  int column;
};

struct WorldCoordinate {
  int x;
  int y;
};

std::unordered_map<int, int> distancesFrom(
    int start, const std::unordered_map<int, std::vector<int>>& adjacencyList) {
  std::unordered_map<int, int> distances{{start, 0}};
  std::queue<int> q;
  q.push(start);

  while (!q.empty()) {
    const int current = q.front();
    q.pop();
    for (const int neighbor : adjacencyList.at(current)) {
      if (distances.find(neighbor) == distances.end()) {
        distances[neighbor] = distances.at(current) + 1;
        q.push(neighbor);
      }
    }
  }

  if (distances.size() != adjacencyList.size()) {
    throw std::invalid_argument("The light grid is disconnected");
  }
  return distances;
}

std::unordered_map<int, GridCoordinate> getGridCoordinates(
    const std::unordered_map<int, std::vector<int>>& adjacencyList) {
  const int sideLength = static_cast<int>(std::sqrt(static_cast<double>(adjacencyList.size())));
  if (sideLength < 2 ||
      static_cast<std::size_t>(sideLength) * sideLength != adjacencyList.size()) {
    throw std::invalid_argument("The light grid is not a square");
  }

  std::vector<int> corners;
  for (const auto& [light, neighbors] : adjacencyList) {
    if (neighbors.size() == 2) {
      corners.push_back(light);
    }
  }
  if (corners.size() != 4) {
    throw std::invalid_argument("Expected exactly four grid corners");
  }
  std::sort(corners.begin(), corners.end());

  const int origin = corners.front();
  const auto originDistances = distancesFrom(origin, adjacencyList);
  std::vector<int> adjacentCorners;
  for (const int corner : corners) {
    if (corner != origin && originDistances.at(corner) == sideLength - 1) {
      adjacentCorners.push_back(corner);
    }
  }
  if (adjacentCorners.size() != 2) {
    throw std::invalid_argument("Could not identify adjacent grid corners");
  }

  const auto topRightDistances = distancesFrom(adjacentCorners[0], adjacencyList);
  const auto bottomLeftDistances = distancesFrom(adjacentCorners[1], adjacencyList);
  std::unordered_map<int, GridCoordinate> coordinates;

  for (const auto& [light, neighbors] : adjacencyList) {
    const int rowNumerator =
        originDistances.at(light) - bottomLeftDistances.at(light) + sideLength - 1;
    const int columnNumerator =
        originDistances.at(light) - topRightDistances.at(light) + sideLength - 1;
    if (rowNumerator % 2 != 0 || columnNumerator % 2 != 0) {
      throw std::invalid_argument("Could not determine integer grid coordinates");
    }

    const int row = rowNumerator / 2;
    const int column = columnNumerator / 2;
    if (row < 0 || row >= sideLength || column < 0 || column >= sideLength) {
      throw std::invalid_argument("Grid coordinate is outside the square");
    }
    coordinates.emplace(light, GridCoordinate{row, column});
  }
  return coordinates;
}

WorldCoordinate part2(const std::unordered_map<int, std::vector<int>>& adjacencyList) {
  const auto gridCoordinates = getGridCoordinates(adjacencyList);
  const auto& one = gridCoordinates.at(1);
  const auto& two = gridCoordinates.at(2);
  const auto& three = gridCoordinates.at(3);

  const WorldCoordinate targetOne{47, 30};
  const WorldCoordinate targetTwo{29, 59};
  const WorldCoordinate targetThree{56, 35};
  const std::array<WorldCoordinate, 4> directions{{
      {1, 0},
      {-1, 0},
      {0, 1},
      {0, -1},
  }};

  for (const auto rowDirection : directions) {
    for (const auto columnDirection : directions) {
      if (rowDirection.x * columnDirection.x + rowDirection.y * columnDirection.y != 0) {
        continue;
      }

      const int originX =
          targetOne.x - rowDirection.x * one.row - columnDirection.x * one.column;
      const int originY =
          targetOne.y - rowDirection.y * one.row - columnDirection.y * one.column;
      const auto toWorld = [&](const GridCoordinate& coordinate) {
        return WorldCoordinate{
            originX + rowDirection.x * coordinate.row + columnDirection.x * coordinate.column,
            originY + rowDirection.y * coordinate.row + columnDirection.y * coordinate.column,
        };
      };

      const auto mappedTwo = toWorld(two);
      const auto mappedThree = toWorld(three);
      if (mappedTwo.x == targetTwo.x && mappedTwo.y == targetTwo.y &&
          mappedThree.x == targetThree.x && mappedThree.y == targetThree.y) {
        return toWorld(gridCoordinates.at(2026));
      }
    }
  }

  throw std::invalid_argument("Could not orient the grid using lights 1, 2, and 3");
}

int main() {
  const auto input = read_lines("input.txt");
  const auto adjacencyList = buildAdjacencyList(input);
  std::cout << part1(adjacencyList) << '\n';
  const auto coordinate = part2(adjacencyList);
  std::cout << coordinate.x << ',' << coordinate.y << '\n';
}