#include "TreeNode.h"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>

int findMax(TreeNode *root) {
  if (root == nullptr)
    return INT32_MIN;
  return std::max(root->data, std::max(findMax(root->left), findMax(root->right)));
}

int findMin(TreeNode *root) {
  if (root == nullptr)
    return INT32_MIN;
  return std::min(root->data, std::min(findMin(root->left), findMin(root->right)));
}

void test_findMinMax() {
  {
    TreeNode *root = new TreeNode(5);
    root->left = new TreeNode(3);
    root->right = new TreeNode(8);
    root->left->left = new TreeNode(1);

    int maxVal = findMax(root); // maxVal = 8
    assert(maxVal == 8);
    int minVal = findMin(root); // minVal = 1
    assert(minVal == 1);
  }
  std::cout << "PASSED" << "\n";
}

int main() {
  test_findMinMax();
}
