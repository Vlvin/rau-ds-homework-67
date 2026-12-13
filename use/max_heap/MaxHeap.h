#pragma once

#include <iostream>
#include <stdexcept>
#include <vector>

template <typename T> class MaxHeap {
private:
public:
  std::vector<T> heap;

  // Вспомогательные методы для навигации
  static size_t parent(size_t i) { return (i > 0) * ((i - 1) / 2); }

  static size_t leftChild(size_t i) { return i * 2 + 1; }

  static size_t rightChild(size_t i) { return i * 2 + 2; }

  // Внутренние методы для поддержания свойства кучи
  void siftUp(size_t i) {
    if (i >= heap.size())
      throw std::out_of_range("siftUp");
    int par_i = parent(i);
    while (i > 0 && heap[i] > heap[par_i]) {
      std::swap(heap[i], heap[par_i]);
      i = par_i;
      par_i = parent(par_i);
    }
  }

  void siftDown(size_t i) {
    if (i > parent(heap.size()))
      return;
    int left_i = leftChild(i);
    int right_i = rightChild(i);

    // for every child check if it even doesn't exist or is is in correct order
    if ((left_i >= heap.size() || heap[left_i] <= heap[i]) && ((right_i >= heap.size() || heap[right_i] <= heap[i])))
      return;

    // swap with biggest
    if (right_i >= heap.size() || heap[left_i] > heap[right_i]) {
      std::swap(heap[i], heap[left_i]);
      i = left_i;
    } else {
      std::swap(heap[i], heap[right_i]);
      i = right_i;
    }
    siftDown(i);
  }

public:
  // Конструкторы
  MaxHeap() = default;

  MaxHeap(const std::vector<T> &data) : heap(data) {
    for (int i = parent(heap.size()); i >= 0; i--)
      siftDown(i);
  }

  // Основные операции
  void push(const T &value) {
    heap.push_back(value);
    siftUp(heap.size() - 1);
  }

  void pop() {
    if (heap.empty())
      throw std::runtime_error("heap is empty");

    std::swap(heap.front(), heap.back());

    heap.pop_back();

    if (!heap.empty())
      siftDown(0);
  }

  const T &top() const { return heap.front(); }

  // Вспомогательные операции
  size_t size() const { return heap.size(); }

  bool empty() const { return heap.empty(); }

  void clear() { return heap.clear(); }

  const std::vector<T> data() const {
    return heap;
  }

  // Дополнительный метод
  static bool isHeap(const std::vector<T> &data) { return _isHeap(data, 0); }

private:
  static bool _isHeap(const std::vector<T> &data, size_t begin) {
    if (begin >= data.size()) { // if node is out of bound of heap
      return true; // this node is a valid heap then
    }

    bool layer_ok = true; // by default node is fine

    size_t left = leftChild(begin);
    size_t right = rightChild(begin);

    if (left < data.size()) // if left child is in bounds of heap
      layer_ok = layer_ok && data[begin] >= data[left]; // layer is fine if child is smaller than parent

    if (right < data.size()) // if right child is in bounds of heap
      layer_ok = layer_ok && data[begin] >= data[right]; // layer is fine if child is smaller than parent

    return layer_ok && _isHeap(data, left) && _isHeap(data, right); // if our node is fine and children are fine then heap is fine
  }
};
