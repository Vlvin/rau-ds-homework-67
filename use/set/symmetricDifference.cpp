

#include <cassert>
#include <set>
#include <vector>

// for future generations

namespace SymDiff {
using T = int;

std::vector<T> symmetricDifference(const std::vector<T> &lv, const std::vector<T> &rv) {
  std::set<T> sd(lv.begin(), lv.end());
  std::set<T> rset(rv.begin(), rv.end());
  for (const T &el : rset) {
    if (sd.count(el) > 0)
      sd.erase(el);
    else
      sd.insert(el);
  }
  return std::vector<T>(sd.begin(), sd.end());
}
} // namespace SymDiff

using SymDiff::symmetricDifference;

void test_symmetricDifference() {
  {
    std::vector<int> arr1 = {1, 2, 3, 4};
    std::vector<int> arr2 = {3, 4, 5, 6};
    auto result = symmetricDifference(arr1, arr2);
    assert(std::set<int>(result.begin(), result.end()) == std::set<int>{1, 2, 5, 6});
  }
}

int main() { test_symmetricDifference(); }
