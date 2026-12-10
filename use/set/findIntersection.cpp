

#include <set>
#include <vector>

std::vector<int> findIntersection(const std::vector<int> &l, const std::vector<int> &r) {
  auto ltmp = std::set(l.begin(), l.end());
  auto rtmp = std::set(r.begin(), r.end());
  ltmp.insert(rtmp.begin(), rtmp.end());
  return std::vector<int>(ltmp.begin(), ltmp.end());
}
