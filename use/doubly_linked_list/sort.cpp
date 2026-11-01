

#include "DLL.h"
#include <cassert>
#include <utility>

void sort(ListNode *head) {
  if (head == nullptr)
    return;
  ListNode *tail = nullptr;
  while (head != tail) {
    auto *ii = head;
    bool list_changed = false;
    while (ii->next != tail) {
      if (ii->data > ii->next->data) {
        std::swap(ii->data, ii->next->data);
        list_changed = true;
      }
      ii = ii->next;
    }
    if (list_changed == false)
      return;
    tail = ii;
  }
}

void test_sort() {
  { // empty list
    bool thrown = false;
    try {
      sort(nullptr);
    } catch (...) {
      thrown = true;
    }
    assert(thrown == false);
  }
  { // normal list
    ListNode* head = ListNode::construct(5, (int[]){3,4,2,5,1});
    ListNode* sorted_head = ListNode::construct(5, (int[]){1,2,3,4,5});
    sort(head);
    assert(head->equals(sorted_head));
  }
}


int main(){
  test_sort();
}
