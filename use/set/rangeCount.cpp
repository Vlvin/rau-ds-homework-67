

#include <cassert>
#include <iostream>
#include <set>

int rangeCount(const std::set<int> &s, int low, int high) {
  auto low_i = s.lower_bound(low);
  int count = 0;
  for (auto ii = low_i; ii != s.end() && *ii <= high; *ii++) {
    count++;
  }
  return count;
}

void test_rangeCount() {
  { // normal test
    std::set<int> s = {1, 3, 5, 7, 9, 11, 13, 15};
    assert(rangeCount(s, 5, 11) == 4); // 4 (элементы: 5, 7, 9, 11)
  }
  { // high is not from set test
    std::set<int> s = {1, 3, 5, 7, 9, 11, 13, 15};
    assert(rangeCount(s, 5, 21) == 6);
  }
  { // high is low
    std::set<int> s = {1, 3, 5, 7, 9, 11, 13, 15};
    assert(rangeCount(s, 5, 5) == 1);
  }
}

int main() {
  test_rangeCount();
}
