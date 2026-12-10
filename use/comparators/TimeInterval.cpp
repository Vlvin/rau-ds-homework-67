

#include <set>
#include <stdexcept>
#include <vector>

class TimeInterval {
public:
  TimeInterval(int start, int end) : _start(start), _end(end) {
    if (start > end)
      throw std::invalid_argument("Interval start must be <= than Interval end");
  }

  bool operator<(const TimeInterval &other) { return this->_end < other._start; }

private:
  int _start;
  int _end;
};

std::vector<TimeInterval> getNonOverlapingIntervals(const std::vector<TimeInterval> &intervals) {
  std::set<TimeInterval> result_s(intervals.begin(), intervals.end());
  return std::vector<TimeInterval>(result_s.begin(), result_s.end());
}

void test_getNonOverlappingIntervals() {
  {
    std::vector<TimeInterval> intervals = {TimeInterval(60, 120), TimeInterval(100, 180), TimeInterval(200, 240)};

    auto merged = getNonOverlapingIntervals(intervals);
    // Ожидаемый результат: [(60,120), (200,240)]
  }
}

int main() {
  test_getNonOverlappingIntervals();
}
