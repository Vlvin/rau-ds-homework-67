

#include <cassert>
#include <cstddef>
#include <iostream>
#include <map>
#include <queue>
#include <vector>

template <typename U = int, typename T = int> struct PairSecondLess {
  bool operator()(const std::pair<U, T> &l, const std::pair<U, T> &r) { return l.second <= r.second; }
};

std::vector<int> topKFrequent(const std::vector<int> &input, const size_t K) {
  std::map<int, int> freqs;
  for (int el : input)
    freqs[el]++;
  std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, PairSecondLess<int, int>> pq(freqs.begin(),
                                                                                                          freqs.end());
  std::vector<int> result;
  result.reserve(K);
  for (int i = 0; i < K; i++) {
    result.push_back(pq.top().first);
    pq.pop();
  }
  return result;
}

void test_topKFrequent() {
  {
    std::vector<int> nums = {1, 1, 1, 2, 2, 3};
    auto result = topKFrequent(nums, 2);
    assert(result[0] == 1);
    assert(result[1] == 2);
  }
}

int main() {
  test_topKFrequent();
}
