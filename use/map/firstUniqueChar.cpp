

#include <cassert>
#include <map>
#include <string>

int firstUniqueChar(const std::string &str) {
  std::map<char, int> freqs;
  for (char ch : str) {
    freqs[ch]++;
  }
  for (int i = 0; i < str.size(); i++)
    if (freqs[str[i]] == 1)
      return i;
  return -1;
}

void test_firstUniqueChar() {
  {
    std::string s = "leetcode";
    assert(firstUniqueChar(s) == 0); // 0 ('l')
  }

  {
    std::string s = "loveleetcode";
    assert(firstUniqueChar(s) == 2); // 2 ('v')
  }
}

int main() { test_firstUniqueChar(); }
