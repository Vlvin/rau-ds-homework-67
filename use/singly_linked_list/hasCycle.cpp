

#include "SLL.h"
#include <cassert>

bool hasCycle(ListNode *head) {
  if (head == nullptr)
    return false;
  auto slow = head, fast = head->next;
  while (fast != nullptr && fast->next != nullptr) {
    if (slow == fast)
      return true;
    slow = slow->next;
    fast = fast->next->next;
  }
  return false;
}

void test_hasCycle() {
  { // empty list
    assert(hasCycle(nullptr) == false);
  }
  { // normal list
    int elems[] = {1, 2, 3, 4};
    ListNode *head = ListNode::construct(4, elems);
    assert(hasCycle(head) == false);
    ListNode::destruct(head);
  }
  { // list with cycle
    int elems[] = {1, 2};
    ListNode *head = ListNode::construct(4, elems);
    head->next->next = head;
    assert(hasCycle(head) == true);
    head->next->next = nullptr;
    ListNode::destruct(head);
  }
}

int main() { test_hasCycle(); }
