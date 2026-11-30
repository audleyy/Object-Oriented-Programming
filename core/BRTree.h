#ifndef LAB3_BRTREE_H
#define LAB3_BRTREE_H

#include <string>
#include <fstream>
#include "serializable.h"

using namespace std;

class RedBlackTree : public ISerializable {
private:
  struct Node {
    int value = 0;
    bool isRed = false;
    Node* left = nullptr;
    Node* right = nullptr;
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
  void appendSubtree(const Node* node, string& result) const;
  int blackHeight(const Node* node, const int* min, const int* max) const;

  bool writeSubtree(ostream& file, const Node* node) const;
  bool readSubtree(istream& file, Node*& node, int depth);

  Node* root;

public:
  RedBlackTree();
  RedBlackTree(const RedBlackTree& other);
  RedBlackTree& operator=(const RedBlackTree& other);
  ~RedBlackTree();

  bool insert(int value);
  bool remove(int value);
  bool contains(int value) const;
  string toString() const;
  void print() const;
  bool valid() const;

  bool serialize(const string& filename) const override;
  bool deserialize(const string& filename) override;
};

#endif
