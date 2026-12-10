#include <cassert>
#include <iostream>
#include <map>
#include <vector>

std::map<int, int> countFrequency(const std::vector<int> &vec) {
  std::map<int, int> freqs;
  for (int elem : vec) {
    freqs[elem] += 1;
  }
  return freqs;
}

void test_countFrequency() {
  { // default case
    std::vector<int> nums = {4, 2, 3, 4, 2, 3, 4, 3, 1, 4};
    auto result = countFrequency(nums);
    // result: {1: 1, 2: 2, 3: 3, 4: 4}
    for (auto &[key, freq] : result) {
      assert(key == freq);
    }
  }
}

int main() { test_countFrequency(); }
