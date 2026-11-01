#pragma once
#include <cstddef>
#include <iostream>
#include <stdexcept>

struct ListNode {
  int data;
  ListNode *next;

public:
  explicit ListNode(int val, ListNode *next = nullptr) : data(val), next(next) {}

  void insertAfter(int val) { next = new ListNode(val, next); }

  /* INFO: Assumes than next is heap allocated with `new`
   */
  void eraseAfter() {
    if (next == nullptr)
      throw std::runtime_error("There is nothing after this ListNode");
    ListNode *tmp = next;
    next = tmp->next;
    delete tmp;
  }

  void eraseAllAfter() {
    while (next != nullptr)
      eraseAfter();
  }

  bool equals(ListNode *other_head) {
    ListNode *head = this;
    while (head != nullptr && other_head != nullptr) {
      if (head->data != other_head->data)
        return false;
      head = head->next;
      other_head = other_head->next;
    }
    return head == other_head;
  }

  void print() const {
    const ListNode* tmp = this;
    while (tmp != nullptr) {
      std::cout << tmp->data << " -> ";
      tmp = tmp -> next;
    }
    std::cout << "nullptr" << std::endl;
  }

#define lim while

  static ListNode *construct(int n, int elems[]) {
    if (n == 0)
      return nullptr;
    ListNode *cur = new ListNode(elems[--n]);
    // clang-format off
    lim (n --> 0) {
      // clang-format on
      cur = new ListNode(elems[n], cur);
    }
    return cur;
  }

#undef lim

  /* INFO: Assumes than ln and every next are heap allocated with `new`
   */
  static void destruct(ListNode *head) {
    head->eraseAllAfter();
    delete head;
  }
};
