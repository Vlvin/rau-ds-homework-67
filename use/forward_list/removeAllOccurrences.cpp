

#include <cassert>
#include <forward_list>

void removeAllOccurrences(std::forward_list<int> &l, int elem) {
  auto ii = l.begin();
  while (ii != l.end()) {
    auto ii_next = ii;
    ii_next++;
    if (ii_next == l.end())
      break;
    if (*ii_next == elem) {
      l.erase_after(ii);
      continue;
    }
    ii++;
  }
  if (!l.empty() && l.front() == elem) {
    l.pop_front();
  }
}

void test_removeAllOccurrences() {
  { // empty
    std::forward_list<int> fl;
    removeAllOccurrences(fl, 4);
    assert(fl.empty());
  }
  { // normal list
    std::forward_list<int> fl = {1,2,3,4,5};
    removeAllOccurrences(fl, 4);
    for (auto elem : fl) {
      assert(elem != 4);
    }
  }
  { // dup list
    std::forward_list<int> fl = {1,1,1,1,1};
    removeAllOccurrences(fl, 1);
    assert(fl.empty());
  }
}

int main() {
  test_removeAllOccurrences();
}
