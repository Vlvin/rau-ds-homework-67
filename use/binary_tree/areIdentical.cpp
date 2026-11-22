#include "TreeNode.h"
#include <cassert>

bool areIdentical(TreeNode *l, TreeNode *r) {
  if (l == r)
    return true;
  if (l == nullptr || r == nullptr)
    return false;
  return l->data == r->data && areIdentical(l->left, r->left) && areIdentical(l->right, r->right);
}

void test_areIdentical() {
  {
    TreeNode *tree1 = new TreeNode(1);
    tree1->left = new TreeNode(2);
    tree1->right = new TreeNode(3);

    TreeNode *tree2 = new TreeNode(1);
    tree2->left = new TreeNode(2);
    tree2->right = new TreeNode(3);

    bool identical = areIdentical(tree1, tree2);
    assert(identical == true);
    // identical = true
  }
}

int main() {
  test_areIdentical();
}
