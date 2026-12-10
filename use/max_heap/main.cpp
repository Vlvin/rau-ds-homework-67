
#include "MaxHeap.h"
#include <cstdint>





int main() {
  MaxHeap<int> skibidi({0,1,2,3,4,5,6,7,8,9});
  while (skibidi.size() > 0) {
    std::cout << skibidi.top() << ' ' << std::flush;;
    skibidi.pop();
  }
  std::cout << std::endl;
}
