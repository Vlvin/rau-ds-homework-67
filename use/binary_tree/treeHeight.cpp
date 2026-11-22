#include "TreeNode.h"
#include <algorithm>
#include <cassert>

int treeHeight(TreeNode *node) {
  if (node == nullptr)
    return 0;
  return 1 + std::max(treeHeight(node->left), treeHeight(node->right));
}

void test_treeHeight() {
  {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);

    int height = treeHeight(root);
    assert(height == 3);
    // height = 3
  }
}

int main() {
  test_treeHeight();
}
