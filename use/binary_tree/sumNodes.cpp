#include "TreeNode.h"
#include <cassert>
#include <iostream>

int sumNodes(TreeNode *root) {
  if (root == nullptr)
    return 0;
  return root->data + sumNodes(root->left) + sumNodes(root->right);
}

void test_sumNodes() {
  {
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);

    int sum = sumNodes(root);
    assert(sum == 10);
    // sum = 10
  }
  std::cout << "PASSED" << std::endl;
}

int main() { test_sumNodes(); }
