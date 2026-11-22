#include "TreeNode.h"
#include <cassert>
#include <utility>

void mirrorTree(TreeNode *root) {
  if (root == nullptr)
    return;
  std::swap(root->left, root->right);
  mirrorTree(root->left);
  mirrorTree(root->right);
}

void test_mirrorTree() {
  {
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);

    mirrorTree(root);
    assert(root->right->data == 2);
    assert(root->left->data == 3);
    assert(root->right->right != nullptr);
    assert(root->right->right->data == 4);
    // Теперь: root->right = 2, root->left = 3, root->right->right = 4
  }
}

int main() {
  test_mirrorTree();
}
