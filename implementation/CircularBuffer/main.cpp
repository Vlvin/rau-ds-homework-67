#include "CircularBuffer.h"
#include <cassert>
#include <iostream>
#include <stdexcept>

// Реализуйте методы CircularBuffer<T>:
//
//   1. CircularBuffer(int capacity)    - конструктор
//   2. ~CircularBuffer()               - деструктор
//   3. CircularBuffer(const &)         - конструктор копирования
//   4. operator=(const &)              - оператор присваивания
//   5. push_back(const T&)             - добавить в конец
//   6. pop_front()                     - удалить с начала
//   7. operator[](int)                 - доступ по индексу
//   8. front()                         - первый элемент
//   9. back()                          - последний элемент
//  10. is_full()                       - буфер полон
//  11. is_empty()                      - буфер пуст
//  12. clear()                         - очистить
//  13. size()                          - количество элементов
//  14. capacity()                      - размер буфера
//
// Напишите для каждой функции один тест:
//   void test_<название_функции>() { ... }
//
// Каждый тест должен проверять:
//   - Нормальный случай
//   - Граничные случаи

void test_push_back() {
  CircularBuffer<int> buf(5);

  // Нормальный случай
  buf.push_back(10);
  assert(buf.size() == 1);
  assert(buf.front() == 10);
  assert(buf.back() == 10);

  buf.push_back(20);
  buf.push_back(30);
  assert(buf.size() == 3);
  assert(buf.back() == 30);

  // Граничный случай: переполнение
  buf.push_back(40);
  buf.push_back(50);
  buf.push_back(60);

  std::cout << "test_push_back passed" << std::endl;
}

// void test_pop_front() { ... }
// void test_operator_bracket() { ... }
// void test_front() { ... }
// void test_back() { ... }
// void test_capacity() { ... }
// void test_size() { ... }
// void test_is_full() { ... }
// void test_is_empty() { ... }
// void test_clear() { ... }
// void test_copy_constructor() { ... }
// void test_assignment_operator() { ... }

void test_pop_front() {
  CircularBuffer<int> buf(5);
  for (int i = 0; i < 4; i++) {
    buf.push_back(i);
  }
  for (int i = 3; i >= 0; i--) {
    assert(buf.size() == i + 1);
    assert(buf.back() == i);
    buf.pop_front();
    assert(buf.size() == i);
    assert(buf.back() == i - 1);
  }
  assert(buf.is_empty() == true);
}

void test_operator_bracket() {
  CircularBuffer<int> buf(5);
  for (int i = 0; i < 4; i++)
    buf.push_back(i);

  for (int i = 0; i < 4; i++)
    assert(buf[i] == i);
}

void test_front() {
  CircularBuffer<int> cb(5);
  bool thrown = false;
  try {
    cb.front();
  } catch (const std::runtime_error &) {
    thrown = true;
  }
  assert(thrown);

  for (int i = 0; i < 4; i++)
    cb.push_back(i);

  assert(cb.front() == 0);
  cb.front() = 5; // mutability
  assert(cb.front() == 5);
}

void test_back() {
  CircularBuffer<int> cb(5);
  bool thrown = false;
  try {
    cb.back();
  } catch (const std::runtime_error &) {
    thrown = true;
  }
  assert(thrown);

  for (int i = 0; i < 4; i++) {
    cb.push_back(i);
    assert(cb.back() == i);
  }
  cb.back() = 5; // mutability
  assert(cb.back() == 5);
}

void test_capacity() {
  CircularBuffer<int> cb(5);
  assert(cb.capacity() == 5);
}

void test_size() {
  CircularBuffer<int> cb(5);
  for (int i = 0; i < cb.capacity(); i++) {
    assert(cb.size() == i);
    cb.push_back(i);
    assert(cb.size() == i + 1);
  }
}

void test_is_full() {
  CircularBuffer<int> cb(5);
  for (int i = 0; i < cb.capacity(); i++) {
    assert(cb.is_full() == false);
    cb.push_back(i);
  }
  assert(cb.is_full() == true);
}

void test_is_empty() {
  CircularBuffer<int> cb(5);
  assert(cb.is_empty() == true);
  cb.push_back(0);
  assert(cb.is_full() == false);
  cb.pop_front();
  assert(cb.is_full() == true);
}

void test_clear() {
  CircularBuffer<int> cb(5);
  cb.push_back(0);
  cb.clear();
  assert(cb.is_empty() == true);
}

void test_copy_constructor() {
  CircularBuffer<int> cb(5);
  for (int i = 0; i < cb.capacity(); i++)
    cb.push_back(i);
  cb.pop_front();
  auto cb2 = cb;
  assert(cb2.size() == cb.size());
  for (int i = 0; i < cb.size(); i++)
    assert(cb[i] == cb2[i]);
}

void test_assignment_operator() {
  CircularBuffer<int> cb(5), cb2(1);
  for (int i = 0; i < cb.capacity(); i++)
    cb.push_back(i);
  cb.pop_front();
  cb2 = cb;
  assert(cb2.size() == cb.size());
  for (int i = 0; i < cb.size(); i++)
    assert(cb[i] == cb2[i]);
}

int main() {
  std::cout << "Running CircularBuffer tests" << std::endl;

  test_push_back();

  test_pop_front();
  test_operator_bracket();
  test_front();
  test_back();
  test_capacity();
  test_size();
  test_is_full();
  test_is_empty();
  test_clear();
  test_copy_constructor();
  test_assignment_operator();
  // Добавляйте свои тесты:
  // test_pop_front();
  // test_operator_bracket();

  std::cout << "All tests passed" << std::endl;
  return 0;
}
