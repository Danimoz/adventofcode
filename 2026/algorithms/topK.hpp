#pragma once
#include <vector>
#include <algorithm>
#include "heap.hpp"

template <typename T>
std::vector<T> topK(const std::vector<T>& items, std::size_t k) {
  if (k == 0) return {};
  MinHeap<T> heap;
  for (const auto& item : items){
    heap.insert(item);
    if (heap.size() > k) heap.extractTop();
  }

  std::vector<T> result;
  while(auto top = heap.extractTop()) result.push_back(*top);
  std::reverse(result.begin(), result.end());
  return result;
}

template <typename T>
std::vector<T> bottomK(const std::vector<T>& items, std::size_t k) {
  if (k == 0) return {};
  MaxHeap<T> heap;
  for (const auto& item : items){
    heap.insert(item);
    if (heap.size() > k) heap.extractTop();
  }

  std::vector<T> result;
  while(auto top = heap.extractTop()) result.push_back(*top);
  std::reverse(result.begin(), result.end());
  return result;
}