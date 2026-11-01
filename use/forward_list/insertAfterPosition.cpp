

#include <cassert>
#include <forward_list>
#include <stdexcept>

void insertAfterPosition(std::forward_list<int> &l, size_t pos, int elem) {
  auto ii = l.begin();
  int i = 0;
  while (ii != l.end() && i != pos) {
    i++;
    ii++;
  }
  if (ii == l.end()) {
    throw std::out_of_range("pos >= list size");
  }
  l.insert_after(ii, elem);
}

void test_insertAfterPosition() {
  { // empty list
    std::forward_list<int> fl;
    insertAfterPosition(fl, 0, 1);
    assert(fl.front() == 1);
  }
  { // normal list
    std::forward_list<int> fl = {1, 2, 3, 4, 5};
    insertAfterPosition(fl, 4, 6);
    int i = 1;
    for (int elem : fl) {
      assert(elem == i);
      i++;
    }
  }
}

int main() { test_insertAfterPosition(); }
