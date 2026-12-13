
#include <cassert>
#include <iostream>
#include <set>
#include <stdexcept>

int findClosest(const std::set<int> &s, int target) {
  if (s.size() == 0)
    throw std::out_of_range("set is empty");
  if (s.count(target) > 0) // target is closest to target in s
    return target;
  auto a_i = s.lower_bound(target); // a_i is next greater than target
  if (a_i == s.end())
    return *(--a_i);
  if (a_i == s.begin())
    return *a_i;
  auto b_i = a_i--; // a_i now is next smaller than target
  if (target - *a_i < *b_i - target)
    return *a_i;
  return *b_i;
}

void test_findClosest() {
  {
    std::set<int> s = {1, 5, 10, 15, 20};
    assert(findClosest(s, 12) == 10);
    assert(findClosest(s, 13) == 15);
  }
  {
    std::set<int> s = {1, 5, 10, 15, 20};
    assert(findClosest(s, 22) == 20);
  }
  { // empty set error
    std::set<int> s = {};
    bool thrown = false;
    try {
      findClosest(s, 22);
    } catch (const std::out_of_range &e) {
      thrown = true;
    }
    assert(thrown);
  }
}

int main() { test_findClosest(); }
