#include "TreeNode.h"
#include <cassert>

int countNodesAtDepth(TreeNode *root, int k) {
  if (root == nullptr || k < 1)
    return 0;
  if (k == 1)
    return 1;
  return countNodesAtDepth(root->left, k - 1) + countNodesAtDepth(root->right, k - 1);
}

void test_countNodesAtDepth() {
  {
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    int count = countNodesAtDepth(root, 3);
    assert(count == 2);
    // count = 2 (узлы 4 и 5)
  }
}

int main() {
  test_countNodesAtDepth();
}
