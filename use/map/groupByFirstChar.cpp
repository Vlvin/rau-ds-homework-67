




#include <map>
#include <string>
#include <vector>
std::map<char, std::string> groupByFirstChar(const std::vector<std::string>& input) {
  std::map<char, std::string> map;
  for (auto str : input) {
    map[str[0]] = str;
  }
  return map;
}
