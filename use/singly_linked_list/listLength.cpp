

#include "SLL.h"
#include <cassert>
#include <cstddef>

std::size_t listLength(ListNode *head) {
  size_t len = 0;
  while (head != nullptr) {
    len++;
    head = head->next;
  }
  return len;
}

void test_listLength() {
  { // empty list
    assert(listLength(nullptr) == 0);
  }
  { // normal list
    int elems[] = {1, 2, 3, 4};
    ListNode *head = ListNode::construct(4, elems);
    assert(listLength(head) == 4);
    ListNode::destruct(head);
  }
}

int main() { test_listLength(); }
