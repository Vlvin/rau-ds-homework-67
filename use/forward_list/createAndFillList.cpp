#include <cstddef>
#include <forward_list>
#include <iostream>

void createAndFillList(const size_t N) {
  std::forward_list<int> l;
  for (size_t i = 1; i <= N; i++)

    l.push_front(i);
  for (auto el : l)
    std::cout << el << ' ';
}

void test_createAndFillList() { createAndFillList(5); }

int main() {
  test_createAndFillList();
}
