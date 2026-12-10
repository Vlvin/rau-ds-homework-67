

#include <cassert>
#include <iostream>
#include <map>
#include <queue>
#include <string>

template <typename U = int, typename T = int> struct PairSecondLess {
  bool operator()(const std::pair<U, T> &l, const std::pair<U, T> &r) { return l.second <= r.second; }
};

bool isIsomorphic(const std::string &l, const std::string &r) {
  if (l.size() != r.size())
    return false;
  std::map<char, int> lfreq;
  std::map<char, int> rfreq;
  for (char ch : l)
    lfreq[ch]++;
  for (char ch : r)
    rfreq[ch]++;
  std::priority_queue<std::pair<char, int>, std::vector<std::pair<char, int>>, PairSecondLess<char, int>> lpq(
      lfreq.begin(), lfreq.end());
  std::priority_queue<std::pair<char, int>, std::vector<std::pair<char, int>>, PairSecondLess<char, int>> rpq(
      rfreq.begin(), rfreq.end());
  while (!(lpq.empty() || rpq.empty())) {
    if (lpq.top().second != rpq.top().second)
      return false;
    lpq.pop();
    rpq.pop();
  }
  return true;
}

void test_isIsomorphic() {
    assert(isIsomorphic("egg", "add") == true);     // 1 (true)
    assert(isIsomorphic("foo", "bar") == false);    // 0 (false)
    assert(isIsomorphic("paper", "title") == true); // 1 (true)
}

int main() { test_isIsomorphic(); }
