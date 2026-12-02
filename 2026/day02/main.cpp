#include <unordered_map>
#include <iostream>
#include "common/input.hpp"

long long calculateDistance(const std::string &input, const std::unordered_map<char, int> &distanceMap)
{
  long long sum = 0;
  for (int i = 0; i < input.size(); ++i)
  {
    char currentChar = input[i];
    char previousChar = i > 0 ? input[i - 1] : 'r';

    if (currentChar != previousChar)
    {
      if (distanceMap.at(currentChar) > distanceMap.at(previousChar))
      {
        sum += distanceMap.at(currentChar) - distanceMap.at(previousChar);
      }
      else
      {
        sum += distanceMap.at(currentChar) + 6 - distanceMap.at(previousChar);
      }
    }
    else
    {
      sum += 6;
    }
  }
  return sum;
}

std::string sortInput(const std::string &input)
{
  std::unordered_map<char, int> counter;
  char items[] = {'r', 'v', 'b', 'g', 'y', 'o'};

  for (int i = 0; i < input.size(); ++i)
  {
    counter[input[i]]++;
  }

  std::string sortedInput;
  for (int i = 0; i < 6; ++i)
  {
    sortedInput.append(counter[items[i]], items[i]);
  }

  return sortedInput;
}

int main()
{
  auto input = readFileIntoString("input.txt");
  std::unordered_map<char, int> distanceMap = {
      {'r', 1},
      {'o', 2},
      {'y', 3},
      {'g', 4},
      {'b', 5},
      {'v', 6}};

  auto p1 = calculateDistance(input, distanceMap);
  auto sortedInput = sortInput(input);
  auto p2 = calculateDistance(sortedInput, distanceMap);

  std::cout << p1 << std::endl;
  std::cout << p2 << std::endl;
}