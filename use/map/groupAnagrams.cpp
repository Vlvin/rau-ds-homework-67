

#include <algorithm>
#include <map>
#include <string>
#include <vector>

std::vector<std::vector<std::string>> groupAnagrams(const std::vector<std::string> &input) {
  std::map<std::string, std::vector<std::string>> groups;
  for (const auto &str : input) {
    std::string cpy = str;
    std::sort(cpy.begin(), cpy.end());
    groups[cpy].push_back(str);
  }
  std::vector<std::vector<std::string>> result;
  result.reserve(groups.size());
  for (auto &[key, group] : groups) {
    result.emplace_back(std::move(group));
  }
  return result;
}

void test_groupAnagrams() {
  {
    std::vector<std::string> words = {"eat", "tea", "tan", "ate", "nat", "bat"};
    auto result = groupAnagrams(words);
  }
}

int main() { test_groupAnagrams(); }
