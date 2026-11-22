#include "TreeNode.h"
#include <cassert>
#include <iostream>

int countNodes(TreeNode *node) {
  if (node == nullptr)
    return 0;
  return 1 + countNodes(node->left) + countNodes(node->right);
}

void test_countNodes() {
  {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);

    int count = countNodes(root);
    assert(count == 4);
    // count = 4
  }
  std::cout << "PASSED" << std::endl;
}

int main() {
  test_countNodes();
}
