




#include <set>
#include <vector>
bool isSubset(const std::vector<int> &superset, const std::vector<int> &subset) {
  std::set<int> tmp(superset.begin(),superset.end());
  for (const auto &el : subset)
    if (tmp.find(el) == tmp.end())
      return false;
  return true;

}
