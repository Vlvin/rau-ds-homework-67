

#include <set>
#include <vector>

std::vector<int> findMissingNumbers(const std::vector<int> &nums, const int N) {
  std::set<int> tmp(nums.begin(), nums.end());
  std::vector<int> result;
  for (int i = 1; i <= N; i++)
    if (tmp.find(i) == tmp.end())
      result.push_back(i);
  return result;
}
