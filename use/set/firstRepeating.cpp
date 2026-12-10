

#include <cassert>
#include <set>
#include <vector>
using T = int;

int firstRepeating(const std::vector<T> &vec) {
  std::set<T> fun;
  for (const auto &elem : vec) {
    if (fun.count(elem) > 0)
      return elem;
    fun.insert(elem);
  }
  return -1;
}

void test_firstRepeating() {
  {
    std::vector<int> nums = {1, 2, 3, 4, 2, 5, 6, 3};
    assert(firstRepeating(nums) == 2); // 2
  }
}

int main() { test_firstRepeating(); }
