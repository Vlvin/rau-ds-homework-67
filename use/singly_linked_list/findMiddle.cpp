

#include "SLL.h"
#include <cassert>

ListNode *findMiddle(ListNode *head) {
  auto slow = head, fast = head;
  while (fast != nullptr && fast->next != nullptr) {
    slow = slow->next;
    fast = fast->next->next;
  }
  return slow;
}

void test_findMiddle() {
  { // empty list
    assert(findMiddle(nullptr) == nullptr);
  }
  { // normal list of odd size
    int elems[] = {1, 2, 3, 4, 5};
    ListNode *head = ListNode::construct(5, elems);
    assert(findMiddle(head)->data == 3);
    ListNode::destruct(head);
  }
  { // normal list of even size
    int elems[] = {1, 2, 3, 4, 5, 6};
    ListNode *head = ListNode::construct(6, elems);
    assert(findMiddle(head)->data == 4);
    ListNode::destruct(head);
  }
}

int main() {
  test_findMiddle();
}
