#include "TreeNode.h"
#include <iostream>

void preorder(TreeNode *node) {
  if (node == nullptr)
    return;
  std::cout << node->data << ' ';
  preorder(node->left);
  preorder(node->right);
}

void inorder(TreeNode *node) {
  if (node == nullptr)
    return;
  inorder(node->left);
  std::cout << node->data << ' ';
  inorder(node->right);
}

void postorder(TreeNode *node) {
  if (node == nullptr)
    return;
  postorder(node->left);
  postorder(node->right);
  std::cout << node->data << ' ';
}

void test_order() {
  TreeNode* root = new TreeNode(1);
  root->left = new TreeNode(2);
  root->right = new TreeNode(3);

  preorder(root);
  std::cout << std::endl;  // Вывод: 1 2 3
  inorder(root);
  std::cout << std::endl;  // Вывод: 2 1 3
  postorder(root);
  std::cout << std::endl;  // Вывод: 2 3 1
}

int main() {
  test_order();
}
