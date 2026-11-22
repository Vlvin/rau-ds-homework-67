#ifndef BINARYSEARCHTREE_H
#define BINARYSEARCHTREE_H

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>

template <typename T> class BinarySearchTree {
  // typedef int T;
private:
  struct Node {
    T data;
    Node *left;
    Node *right;

    Node(const T &d, Node *p = nullptr, Node *l = nullptr, Node *r = nullptr) : data(d), left(l), right(r) {}
  };

  Node *_root = nullptr;
  int _size = 0;

  Node *insert_recursive(Node *node, const T &value) {
    if (node == nullptr) {
      _size++;
      return new Node(value);
    }
    if (value < node->data)
      node->left = insert_recursive(node->left, value);
    else if (node->data < value)
      node->right = insert_recursive(node->right, value);
    return node;
  }

  Node *remove_recursive(Node *node, const T &value) {
    if (node == nullptr)
      return nullptr;
    if (value < node->data) {
      Node *tmp = remove_recursive(node->left, value);
      if (tmp != node->left) {
        delete node->left;
        node->left = tmp;
        _size--;
      }
    } else if (node->data < value) {
      Node *tmp = remove_recursive(node->right, value);
      if (tmp != node->right) {
        delete node->right;
        node->right = tmp;
        _size--;
      }
    } else {
      _size--;
      if (node->right == nullptr && node->left != nullptr) {
        return node->left;
      } else if (node->left == nullptr && node->right != nullptr) {
        return node->right;
      } else if (node->left && node->right) {
        node->right = ultra_rotate_right(node->right);
        Node *tmpr = node->right;
        tmpr->left = node->left;
        return tmpr;
      } else
        return nullptr;
    }
    return node;
  }

  const Node *find_recursive(Node *node, const T &value) const {
    Node *parent;
    while (node != nullptr) {
      if (value == node->data)
        return node;
      parent = node;
      if (value < node->data)
        node = node->left;
      else
        node = node->right;
    }
    return parent;
  }

  Node *find_recursive(Node *node, const T &value) {
    Node *parent;
    while (node != nullptr) {
      if (value == node->data)
        return node;
      parent = node;
      if (value < node->data)
        node = node->left;
      else
        node = node->right;
    }
    return parent;
  }

  void clear_recursive(Node *node) {
    if (node == nullptr)
      return;
    clear_recursive(node->left);
    clear_recursive(node->right);
    delete node;
  }

  int height_recursive(Node *node) const {
    if (node == nullptr)
      return 0;
    return 1 + std::max(height_recursive(node->left), height_recursive(node->right));
  }

  void inorder_recursive(Node *node) const {
    if (node == nullptr)
      return;
    inorder_recursive(node->left);
    std::cout << node->data << '\n';
    inorder_recursive(node->right);
  }

  void preorder_recursive(Node *node) const {
    if (node == nullptr)
      return;
    std::cout << node->data << '\n';
    preorder_recursive(node->left);
    preorder_recursive(node->right);
  }

  void postorder_recursive(Node *node) const {
    if (node == nullptr)
      return;
    std::cout << node->data << '\n';
    postorder_recursive(node->left);
    postorder_recursive(node->right);
  }

  // bring up leftmost element
  Node *ultra_rotate_right(Node *node) {
    if (node == nullptr)
      return nullptr;
    node->left = ultra_rotate_right(node->left);
    if (node->left == nullptr)
      return node;
    Node *new_parent = node->left->right;
    node->left->right = node;
    node->left = new_parent;
    return new_parent;
  }

  Node *copy_branches(Node *dst, Node *src) {
    if (src == nullptr)
      return dst;
    if (dst == nullptr) {
      dst = new Node(src->data);
    }
    dst->left = copy_branches(dst->left, dst->left);
    dst->right = copy_branches(dst->right, dst->right);
    return dst;
  }

public:
  /// 1. Конструктор по умолчанию
  BinarySearchTree() = default;

  /// 2. Деструктор
  ~BinarySearchTree() {
    clear_recursive(_root);
    _root = nullptr;
  }

  /// 3. Конструктор копирования
  BinarySearchTree(const BinarySearchTree &other) : _root(copy_branches(nullptr, other._root)), _size(other._size) {}

  /// 4. Оператор присваивания
  BinarySearchTree &operator=(const BinarySearchTree &other) {
    if (this == &other)
      return *this;

    _root = copy_branches(nullptr, other._root);
    _size = other._size;
    return *this;
  }

  /// 5. insert(const T& value) - вставить
  void insert(const T &value) { _root = insert_recursive(_root, value); }

  /// 6. remove(const T& value) - удалить
  void remove(const T &value) {
    Node *tmp = remove_recursive(_root, value);
    if (tmp != _root) {
      delete _root;
    }
    _root = tmp;
  }

  /// 7. find(const T& value) - найти элемент
  bool find(const T &value) const { 
    const Node* tmp = find_recursive(_root, value);
    if (tmp == nullptr) return false;
    return tmp->data == value;
  }

  /// 8. inorder() - обход в порядке (выводит на консоль)
  void inorder() const { inorder_recursive(_root); }

  /// 9. preorder() - префиксный обход
  void preorder() const { preorder_recursive(_root); }

  /// 10. postorder() - постфиксный обход
  void postorder() const { postorder_recursive(_root); }

  /// 11. size() - количество элементов
  int size() const { return _size; }

  /// 12. height() - высота дерева
  int height() const { return height_recursive(_root); }

  /// 13. clear() - очистить
  void clear() {
    clear_recursive(_root);
    _root = nullptr;
    _size = 0;
  }

  /// 14. is_empty() - пусто ли
  bool is_empty() const { return _root == nullptr; }
};

#endif // BINARYSEARCHTREE_H
