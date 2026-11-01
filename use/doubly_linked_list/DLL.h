#pragma once

struct ListNode {
  int data;
  ListNode *next;
  ListNode *prev;

public:
  explicit ListNode(int val, ListNode *n = nullptr, ListNode *p = nullptr) : data(val), next(n), prev(p) {}

  static ListNode *construct(int n, int elems[]) {
    if (n == 0)
      return nullptr;
    ListNode *cur_head = new ListNode(elems[--n]);
    while (n-- > 0) {
      cur_head = new ListNode(elems[n], cur_head);
      cur_head->next->prev = cur_head;
    }
    return cur_head;
  }

  static void destruct(ListNode *head) {
    if (head == nullptr)
      return;
    head->eraseAllAfter();
    delete head;
  }

  void insertAfter(int val) {
    ListNode *tmp = new ListNode(val, next, this);
    if (next != nullptr)
      next->prev = tmp;
    next = tmp;
  }

  void eraseAfter() {
    ListNode *tmp = next;
    next = tmp->next;
    delete tmp;
    if (next != nullptr)
      next->prev = this;
  }

  void eraseAllAfter() {
    while (next != nullptr)
      eraseAfter();
  }

  bool equals(ListNode *other_head) {
    auto *head = this;
    while (head != nullptr && other_head != nullptr){
      if (head->data != other_head->data)
        return false;
      head = head->next;
      other_head = other_head->next;
    }
    return (head == other_head);
  }
};
