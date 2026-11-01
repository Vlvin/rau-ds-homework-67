

#include "DLL.h"
#include <cassert>
#include <stdexcept>

/*
 * @return - first non-null node if there is one
 */
ListNode *erase(ListNode *node) {
  if (node == nullptr)
    throw std::invalid_argument("node can't be nullptr");
  ListNode *prev = node->prev;
  ListNode *next = node->next;
  delete node;
  if (prev != nullptr)
    prev->next = next;
  if (next != nullptr)
    next->prev = prev;
  if (prev != nullptr)
    return prev;
  return next;
}

void test_erase() {
  { // empty list
    bool thrown = false;
    try {
      erase(nullptr);
    } catch (std::invalid_argument &) {
      thrown = true;
    }
    assert(thrown);
  }
  { // normal list head deletion
    ListNode *head = ListNode::construct(5, (int[]){1, 2, 3, 4, 5});
    auto *head_next = head->next;
    auto *neo_head = erase(head);
    assert(neo_head == head_next);
    assert(neo_head->prev == nullptr);
    assert(neo_head->next->prev == neo_head);
    ListNode::destruct(neo_head);
  }
  { // normal list non-head deletion
    ListNode *head = ListNode::construct(5, (int[]){1, 2, 3, 4, 5});
    assert(erase(head->next) == head);
    assert(head->next->data == 3);
    assert(head->next->prev == head);
    ListNode::destruct(head);
  }
}


int main() {
  test_erase();
}
