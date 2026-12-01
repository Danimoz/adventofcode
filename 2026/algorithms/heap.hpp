#pragma once
#include <vector>
#include <optional>
#include <functional>

template <typename T, typename Compare = std::less<T>>
class Heap {
public:
  void insert(T value) {
    heap.push_back(value);
    heapifyUp();
  }
  std::optional<T> extractTop(){
    if (heap.empty()) return std::nullopt;
    T topValue = heap.front();
    heap.front() = heap.back();
    heap.pop_back();
    if (!heap.empty()) heapifyDown();
    return topValue;
  }
  std::optional<T> peek() const {
    if (heap.empty()) return std::nullopt;
    return heap.front();
  }
  std::size_t size() const {
    return heap.size();
  }
  bool empty() const {
    return heap.empty();
  }


private:
  std::vector<T> heap;
  Compare cmp;
  void heapifyUp() {
    std::size_t index = heap.size() - 1;

    while (index > 0){
      std::size_t parentIndex = (index - 1) / 2;
      if (!cmp(heap[parentIndex], heap[index])) break;
      std::swap(heap[parentIndex], heap[index]);
      index = parentIndex;
    }
  }

  void heapifyDown() {
    std::size_t index = 0;
    std::size_t size = heap.size();
    while (true) {
      std::size_t leftChild = 2 * index + 1;
      std::size_t rightChild = 2 * index + 2;
      std::size_t largest = index;

      if (leftChild < size && cmp(heap[largest], heap[leftChild])) {
        largest = leftChild;
      }
      if (rightChild < size && cmp(heap[largest], heap[rightChild])) {
        largest = rightChild;
      }
      if (largest == index) break;
      std::swap(heap[index], heap[largest]);
      index = largest;
    }
  }
};

template <typename T> using MaxHeap = Heap<T, std::less<T>>;
template <typename T> using MinHeap = Heap<T, std::greater<T>>;