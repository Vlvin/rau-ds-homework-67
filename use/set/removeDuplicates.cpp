




#include <cassert>
#include <set>
#include <vector>
std::vector<int> removeDuplicates(const std::vector<int> &vec) {
  std::set<int> tmp(vec.begin(), vec.end());
  return std::vector<int>(tmp.begin(), tmp.end());
}

void test_removeDuplicates() {
  {
    auto no_dup = removeDuplicates({0,0,0,0,0,1,1,2,2,3,3,4,4,5,6,7,8,9});
    for (int i = 0; i <= 9; i++) {
      assert(no_dup[i] == i);
    }
  }
}

int main() {
  test_removeDuplicates();
}
