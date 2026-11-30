#ifndef LAB3_FORWARDLIST_H
#define LAB3_FORWARDLIST_H

#include <string>
#include "serializable.h"

using namespace std;

class ForwardList : public ISerializable {
private:
  struct Node {
    string value;
    Node* next = nullptr;
  };

  Node* findNode(const string& value) const;
  Node* findPrevious(const Node* node) const;
  void appendReverse(const Node* node, string& result) const;

  Node* head;

public:
  ForwardList();
  ForwardList(const ForwardList& other);
  ForwardList& operator=(const ForwardList& other);
  ~ForwardList();

  void addToHead(const string& value);
  void addToTail(const string& value);
  bool addBefore(const string& target, const string& value);
  bool addAfter(const string& target, const string& value);
  bool deleteHead();
  bool deleteTail();
  bool deleteBefore(const string& target);
  bool deleteAfter(const string& target);
  bool deleteCurrent(const string& target);
  string toReverseString() const;
  string indexString(int index) const;
  string toString() const;
  void printRegular() const;
  void printReverse() const;
  void printIndex(int index) const;

  bool serialize(const string& filename) const override;
  bool deserialize(const string& filename) override;
};

#endif
