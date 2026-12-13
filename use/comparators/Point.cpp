#include <cassert>
#include <iostream>
#include <ostream>
#include <set>
#include <vector>

class Point {
public:
  Point(int x = 0, int y = 0) : _x(x), _y(y) {}

  bool operator<(const Point &other) const {
    if (_x == other._x)
      return _y < other._y;
    return (_x < other._x);
  }

  void print(std::ostream &os = std::cout) const { os << "(" << _x << "," << _y << ")"; }

private:
  int _x;
  int _y;
};

std::vector<Point> uniquePoints(std::vector<Point> &vec) {
  std::set<Point> sorted(vec.begin(), vec.end());
  return std::vector<Point>(sorted.begin(), sorted.end());
}

void test_uniquePoints() {
  {
    std::vector<Point> points = {Point(1, 2), Point(3, 4), Point(1, 2), Point(2, 3)};
    auto result = uniquePoints(points);
    std::set<Point> reset(result.begin(), result.end());
    std::set<Point> expected = {{1, 2}, {2, 3}, {3, 4}};
    assert(reset == expected);
  }
}
