

#include "SLL.h"
#include <cassert>

size_t removeDuplicates(ListNode *head) {
  size_t removed = 0;
  while (head != nullptr && head->next != nullptr) {
    if (head->data == head->next->data) {
      head->eraseAfter();
      removed++;
    } else {
      head = head->next;
    }
  }
  return removed;
}

void test_removeDulpicates() {
  { // empty list
    assert(removeDuplicates(nullptr) == 0);
  }
  { // normal list with no duplicates
    int elems[] = {1, 2, 3, 4};
    ListNode *head = ListNode::construct(4, elems);
    assert(removeDuplicates(head) == 0);
    ListNode::destruct(head);
  }
  { // normal list with duplicates
    int elems[] = {1, 1, 2};
    ListNode *head = ListNode::construct(3, elems);
    int result_elems[] = {1, 2};
    ListNode *result_head = ListNode::construct(2, result_elems);

    assert(removeDuplicates(head) == 1);
    assert(head->equals(result_head));

    ListNode::destruct(result_head);
    ListNode::destruct(head);
  }
  { // normal list with duplicates
    int elems[] = {1, 1, 2, 3, 3};
    ListNode *head = ListNode::construct(5, elems);
    int result_elems[] = {1, 2, 3};
    ListNode *result_head = ListNode::construct(3, result_elems);

    assert(removeDuplicates(head) == 2);
    assert(head->equals(result_head));

    ListNode::destruct(result_head);
    ListNode::destruct(head);
  }
}

int main() {
  test_removeDulpicates();
}
