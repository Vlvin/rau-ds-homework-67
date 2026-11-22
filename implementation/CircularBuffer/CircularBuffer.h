#ifndef CIRCULARBUFFER_H
#define CIRCULARBUFFER_H

#include <stdexcept>

template <typename T> class CircularBuffer {
private:
  T *_data;
  int _capacity;
  int _head;
  int _tail;
  int _size;

public:
  /// 1. Конструктор с capacity
  explicit CircularBuffer(int capacity) : _data(new T[capacity]), _capacity(capacity), _head(0), _tail(0), _size(0) {
    if (capacity <= 0)
      throw std::invalid_argument("wrong capacity of CB");
  }

  /// 2. Деструктор
  ~CircularBuffer() { delete[] _data; }

  /// 3. Конструктор копирования
  CircularBuffer(const CircularBuffer &other)
      : _data(new T[other._capacity]), _capacity(other._capacity), _size(other._size), _tail(other._size) {
    for (int i = 0, other_i = other._tail; i < other._size && other_i < other._tail;
         i++, other_i = (other_i + 1) % other._size) {
      _data[i] = other._data[other_i];
    }
  }

  /// 4. Оператор присваивания
  CircularBuffer &operator=(const CircularBuffer &other) {
    if (this == &other)
      return *this;
    delete[] _data;

    _data = new T[other._capacity];
    _capacity = other._capacity;
    _size = other._size;
    _tail = other._size;

    for (int i = 0; i < other._size; i++) {
      _data[i] = other._data[(other._tail + i) % other._capacity];
    }
    return *this;
  }

  /// 5. push_back(const T& x) - добавить в конец
  void push_back(const T &x) {
    if (is_full())
      throw std::runtime_error("CB is full");
    _data[_tail] = x;
    _tail = (_tail + 1) % _capacity;
  }

  /// 6. pop_front() - удалить с начала
  void pop_front() {
    if (is_empty())
      throw std::runtime_error("CB is empty");
    _head = (_head + 1) % _capacity;
  }

  /// 7. operator[](int index) - доступ по индексу
  T &operator[](int index) { return _data[(_head + index) % _capacity]; }

  const T &operator[](int index) const { return _data[(_head + index) % _capacity]; }

  /// 8. front() - первый элемент
  T &front() {
    if (is_empty())
      throw std::runtime_error("CB is empty");
    return _data[_head];
  }

  const T &front() const {
    if (is_empty())
      throw std::runtime_error("CB is empty");
    return _data[_head];
  }

  /// 9. back() - последний элемент
  T &back() {
    if (is_empty())
      throw std::runtime_error("CB is empty");
    return _data[(_tail + _capacity - 1) % _capacity];
  }

  const T &back() const {
    if (is_empty())
      throw std::runtime_error("CB is empty");
    return _data[(_tail + _capacity - 1) % _capacity];
  }

  /// 10. is_full() - буфер полон
  bool is_full() const { return (_tail + 1) % _capacity == _head; }

  /// 11. is_empty() - буфер пуст
  bool is_empty() const { return _tail == _head; }

  /// 12. clear() - очистить
  void clear() { _tail = _head; }

  /// 13. capacity() - логический размер буфера
  int capacity() const { return _capacity - 1; }

  /// 14. size() - количество элементов
  int size() const {
    if (_tail < _head)
      return _capacity - _head + _tail;
    return _tail - _head;
  }
};

#endif // CIRCULARBUFFER_H
