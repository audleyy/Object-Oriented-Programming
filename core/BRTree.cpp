#include "BRTree.h"

#include <iostream>
#include <new>
#include <utility>

using namespace std;

RedBlackTree::RedBlackTree() : root(nullptr) {}

RedBlackTree::RedBlackTree(const RedBlackTree& other) : RedBlackTree() {
  copySubtree(root, other.root);
}

RedBlackTree& RedBlackTree::operator=(const RedBlackTree& other) {
  if (this == &other) return *this;

  RedBlackTree copy(other);
  swap(root, copy.root);

  return *this;
}

RedBlackTree::~RedBlackTree() {
  deleteSubtree(root);
}

void RedBlackTree::copySubtree(Node*& destination, const Node* source) {
  if (source == nullptr) return;

  destination = new Node{source->value, source->isRed, nullptr, nullptr};

  copySubtree(destination->left, source->left);
  copySubtree(destination->right, source->right);
}

void RedBlackTree::deleteSubtree(Node* node) {
  if (node == nullptr) return;

  deleteSubtree(node->left);
  deleteSubtree(node->right);

  delete node;
}

bool RedBlackTree::isRed(const Node* subtreeRoot) const {
  return subtreeRoot != nullptr && subtreeRoot->isRed;
}

void RedBlackTree::rotateRight(Node*& subtreeRoot) {
  if (subtreeRoot == nullptr || subtreeRoot->left == nullptr) return;

  Node* newRoot = subtreeRoot->left;
  Node* subtree = newRoot->right;

  newRoot->right = subtreeRoot;
  subtreeRoot->left = subtree;

  subtreeRoot = newRoot;
}

void RedBlackTree::rotateLeft(Node*& subtreeRoot) {
  if (subtreeRoot == nullptr || subtreeRoot->right == nullptr) return;

  Node* newRoot = subtreeRoot->right;
  Node* subtree = newRoot->left;

  newRoot->left = subtreeRoot;
  subtreeRoot->right = subtree;

  subtreeRoot = newRoot;
}

void RedBlackTree::balance(Node*& subtreeRoot) {
  if (subtreeRoot == nullptr || isRed(subtreeRoot)) return;

  if (isRed(subtreeRoot->left) && isRed(subtreeRoot->left->left)) {
    rotateRight(subtreeRoot);
  } else if (isRed(subtreeRoot->left) && isRed(subtreeRoot->left->right)) {
    rotateLeft(subtreeRoot->left);
    rotateRight(subtreeRoot);
  } else if (isRed(subtreeRoot->right) && isRed(subtreeRoot->right->right)) {
    rotateLeft(subtreeRoot);
  } else if (isRed(subtreeRoot->right) && isRed(subtreeRoot->right->left)) {
    rotateRight(subtreeRoot->right);
    rotateLeft(subtreeRoot);
  } else {
    return;
  }

  subtreeRoot->isRed = true;
  subtreeRoot->left->isRed = false;
  subtreeRoot->right->isRed = false;
}

bool RedBlackTree::insertRecursive(Node*& subtreeRoot, int value) {
  if (subtreeRoot == nullptr) {
    subtreeRoot = new (nothrow) Node{value, true, nullptr, nullptr};

    return subtreeRoot != nullptr;
  }

  if (value == subtreeRoot->value) return false;

  Node*& child = value < subtreeRoot->value ? subtreeRoot->left : subtreeRoot->right;

  if (!insertRecursive(child, value)) return false;

  balance(subtreeRoot);

  return true;
}

bool RedBlackTree::insert(int value) {
  if (!insertRecursive(root, value)) return false;

  root->isRed = false;

  return true;
}

bool RedBlackTree::balanceAfterDeleteLeft(Node*& subtreeRoot) {
  Node* sibling = subtreeRoot->right;

  if (isRed(sibling)) {
    sibling->isRed = false;
    subtreeRoot->isRed = true;
    rotateLeft(subtreeRoot);
    balanceAfterDeleteLeft(subtreeRoot->left);

    return false;
  }

  if (sibling == nullptr || (!isRed(sibling->left) && !isRed(sibling->right))) {
    if (sibling != nullptr) sibling->isRed = true;
    if (isRed(subtreeRoot)) {
      subtreeRoot->isRed = false;

      return false;
    }

    return true;
  }

  if (!isRed(sibling->right)) {
    sibling->left->isRed = false;
    sibling->isRed = true;
    rotateRight(subtreeRoot->right);
    sibling = subtreeRoot->right;
  }

  sibling->isRed = subtreeRoot->isRed;
  subtreeRoot->isRed = false;
  if (sibling->right != nullptr) sibling->right->isRed = false;
  rotateLeft(subtreeRoot);

  return false;
}

bool RedBlackTree::balanceAfterDeleteRight(Node*& subtreeRoot) {
  Node* sibling = subtreeRoot->left;

  if (isRed(sibling)) {
    sibling->isRed = false;
    subtreeRoot->isRed = true;
    rotateRight(subtreeRoot);
    balanceAfterDeleteRight(subtreeRoot->right);

    return false;
  }

  if (sibling == nullptr || (!isRed(sibling->left) && !isRed(sibling->right))) {
    if (sibling != nullptr) sibling->isRed = true;
    if (isRed(subtreeRoot)) {
      subtreeRoot->isRed = false;

      return false;
    }

    return true;
  }

  if (!isRed(sibling->left)) {
    sibling->right->isRed = false;
    sibling->isRed = true;
    rotateLeft(subtreeRoot->left);
    sibling = subtreeRoot->left;
  }

  sibling->isRed = subtreeRoot->isRed;
  subtreeRoot->isRed = false;
  if (sibling->left != nullptr) sibling->left->isRed = false;
  rotateRight(subtreeRoot);

  return false;
}

bool RedBlackTree::removeRecursive(Node*& subtreeRoot, int val, bool& blackHeightDecreased) {
  if (subtreeRoot == nullptr) {
    blackHeightDecreased = false;

    return false;
  }

  bool removed;

  if (val < subtreeRoot->value) {
    removed = removeRecursive(subtreeRoot->left, val, blackHeightDecreased);

    if (blackHeightDecreased) {
      blackHeightDecreased = balanceAfterDeleteLeft(subtreeRoot);
    }
  } else if (val > subtreeRoot->value) {
    removed = removeRecursive(subtreeRoot->right, val, blackHeightDecreased);

    if (blackHeightDecreased) {
      blackHeightDecreased = balanceAfterDeleteRight(subtreeRoot);
    }
  } else if (subtreeRoot->left != nullptr && subtreeRoot->right != nullptr) {
    Node* next = subtreeRoot->right;

    while (next->left != nullptr) {
      next = next->left;
    }

    subtreeRoot->value = next->value;
    removed = removeRecursive(subtreeRoot->right, next->value, blackHeightDecreased);

    if (blackHeightDecreased) {
      blackHeightDecreased = balanceAfterDeleteRight(subtreeRoot);
    }
  } else {
    Node* oldRoot = subtreeRoot;

    subtreeRoot = subtreeRoot->left != nullptr ? subtreeRoot->left : subtreeRoot->right;
    blackHeightDecreased = !oldRoot->isRed;

    if (blackHeightDecreased && isRed(subtreeRoot)) {
      subtreeRoot->isRed = false;
      blackHeightDecreased = false;
    }

    delete oldRoot;

    return true;
  }

  return removed;
}

bool RedBlackTree::remove(int value) {
  bool blackHeightDecreased = false;
  bool removed = removeRecursive(root, value, blackHeightDecreased);

  if (root != nullptr) root->isRed = false;

  return removed;
}

bool RedBlackTree::contains(int value) const {
  const Node* current = root;

  while (current != nullptr) {
    if (value == current->value) return true;

    current = value < current->value ? current->left : current->right;
  }

  return false;
}

void RedBlackTree::appendSubtree(const Node* node, string& result) const {
  if (node == nullptr) return;

  result += to_string(node->value);
  result += node->isRed ? "(R) " : "(B) ";
  appendSubtree(node->left, result);
  appendSubtree(node->right, result);
}

string RedBlackTree::toString() const {
  string result;
  appendSubtree(root, result);

  return result + '\n';
}

void RedBlackTree::print() const {
  cout << toString();
}

int RedBlackTree::blackHeight(const Node* node, const int* min, const int* max) const {
  if (node == nullptr) return 1;
  if (min != nullptr && node->value <= *min) return -1;
  if (max != nullptr && node->value >= *max) return -1;
  if (node->isRed && (isRed(node->left) || isRed(node->right))) return -1;

  int left = blackHeight(node->left, min, &node->value);
  int right = blackHeight(node->right, &node->value, max);

  if (left < 0 || left != right) return -1;

  return left + !node->isRed;
}

bool RedBlackTree::valid() const {
  return !isRed(root) && blackHeight(root, nullptr, nullptr) > 0;
}
