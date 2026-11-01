

#include "DLL.h"
#include <cassert>
#include <utility>

ListNode *reverse(ListNode *head) {
  if (head == nullptr)
    return head;
  while (head->next != nullptr) {
    std::swap(head->next, head->prev);
    head = head->prev;
  }
  std::swap(head->next, head->prev);
  return head;
}

void test_reverse() {
  { // empty list
    assert(reverse(nullptr) == nullptr);
  }
  { // normal list
    ListNode *list_head = ListNode::construct(5, (int[]){1, 2, 3, 4, 5});
    ListNode *reversed_list_head = ListNode::construct(5, (int[]){5, 4, 3, 2, 1});
    list_head = reverse(list_head);
    assert(list_head->equals(reversed_list_head));
  }
}

int main() {
  test_reverse();
}
