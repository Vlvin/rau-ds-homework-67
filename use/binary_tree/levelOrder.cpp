#include "TreeNode.h"
#include <iostream>
#include <queue>

void levelOrder(TreeNode *root) {
  if (root == nullptr)
    return;
  std::queue<TreeNode *> nodes{{root}};
  while (!nodes.empty()) {
    TreeNode *curr = nodes.front();
    nodes.pop();
    if (curr->left)
      nodes.push(curr->left);
    if (curr->right)
      nodes.push(curr->right);
    std::cout << curr->data << ' ';
  }
}

void test_levelOrder() {
  {
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    levelOrder(root);
    // Вывод: 1 2 3 4 5
  }
}

int main() { test_levelOrder(); }
