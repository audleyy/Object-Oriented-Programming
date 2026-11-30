#ifndef LAB3_LIST_H
#define LAB3_LIST_H

#include <string>
#include "serializable.h"

using namespace std;

class List : public ISerializable {
private:
  struct Node {
    string value;
    Node* next = nullptr;
    Node* prev = nullptr;
  };

  Node* findNode(const string& value) const;
  void insertBetween(Node* previous, Node* next, const string& value);
  void deleteNode(Node* node);

  Node* head;
  Node* tail;

public:
  List();
  List(const List& other);
  List& operator=(const List& other);
  ~List();

  void addHead(const string& value);
  void addTail(const string& value);
  bool addBefore(const string& target, const string& value);
  bool addAfter(const string& target, const string& value);
  bool delHead();
  bool delTail();
  bool delBefore(const string& target);
  bool delAfter(const string& target);
  bool delCurrent(const string& target);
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
