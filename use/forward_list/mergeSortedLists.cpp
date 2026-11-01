#include <cassert>
#include <forward_list>
#include <iostream>

void mergeSortedLists(std::forward_list<int> &l, std::forward_list<int> &r) {
  bool was_empty = l.empty();
  if (was_empty) {
    l.push_front(0);
  }
  decltype(l.begin()) lii_prev;
  auto lii = l.begin();
  auto rii = r.begin();
  while (lii != l.end() && rii != r.end()) {
    if (*lii < *rii) {
      // l.insert_after(lii, *rii);
      lii_prev = lii++;
      // rii++;
    } else {
      std::swap(*lii, *rii);
      l.insert_after(lii, *rii);
      lii_prev = lii++;
      rii++;
    }
  }
  while (rii != r.end()) {
    l.insert_after(lii_prev, *rii);
    rii++;
    lii_prev++;
  }
  r.clear();
  if (was_empty)
    l.pop_front();
}

void test_mergeSortedLists() {
  { // normal lists
    std::forward_list<int> l = {1, 2, 2};
    std::forward_list<int> r = {1, 2, 3};
    std::forward_list<int> expected = {1, 1, 2, 2, 2, 3};
    mergeSortedLists(l, r);
    assert(l == expected);
    assert(r.empty());
  }
  { // l is empty
    std::forward_list<int> l = {};
    std::forward_list<int> r = {1, 2, 3};
    std::forward_list<int> expected = r;
    mergeSortedLists(l, r);
    assert(l == expected);
    assert(r.empty());
  }
  { // r is empty
    std::forward_list<int> l = {1, 2, 3};
    std::forward_list<int> r = {};
    std::forward_list<int> expected = l;
    mergeSortedLists(l, r);
    assert(l == expected);
    assert(r.empty());
  }
  { // both are empty
    std::forward_list<int> l = {};
    std::forward_list<int> r = {};
    mergeSortedLists(l, r);
    assert(l.empty());
    assert(r.empty());
  }
}

int main() {
  // TODO: make tests
  test_mergeSortedLists();
}
