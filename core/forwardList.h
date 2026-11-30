#ifndef LAB3_FORWARDLIST_H
#define LAB3_FORWARDLIST_H

#include <string>

using std::string;

class ForwardList {
private:
  struct Node {
    string value;
    Node* next;
  };

  Node* findNode(const string& value) const;
  Node* findPrevious(const Node* node) const;
  void printReverseFrom(const Node* node) const;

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
  void printRegular() const;
  void printReverse() const;
  void printIndex(int index) const;
};

#endif
