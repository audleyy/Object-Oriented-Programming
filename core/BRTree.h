#ifndef LAB3_BRTREE_H
#define LAB3_BRTREE_H



class RedBlackTree {
private:
  struct Node {
    int value;
    bool isRed;
    Node* left;
    Node* right;
  };

  bool isRed(const Node* node) const;
  void rotateLeft(Node*& subtreeRoot);
  void rotateRight(Node*& subtreeRoot);
  void balance(Node*& subtreeRoot);
  bool insertRecursive(Node*& subtreeRoot, int value);
  bool balanceAfterDeleteLeft(Node*& subtreeRoot);
  bool balanceAfterDeleteRight(Node*& subtreeRoot);
  bool removeRecursive(Node*& subtreeRoot, int value, bool& blackHeightDecreased);
  void copySubtree(Node*& destination, const Node* source);
  void deleteSubtree(Node* node);
  void printSubtree(const Node* node) const;
  int blackHeight(const Node* node, long long min, long long max) const;

  Node* root;

public:
  RedBlackTree();
  RedBlackTree(const RedBlackTree& other);
  RedBlackTree& operator=(const RedBlackTree& other);
  ~RedBlackTree();

  bool insert(int value);
  bool remove(int value);
  bool contains(int value) const;
  void print() const;
  bool valid() const;
};

#endif
