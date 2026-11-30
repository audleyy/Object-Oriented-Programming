#ifndef LAB3_STACK_H
#define LAB3_STACK_H

#include <string>
#include "serializable.h"

using namespace std;

class Stack : public ISerializable {
private:
  struct Node {
    string value;
    Node* next = nullptr;
  };

  Node* head;

public:
  Stack();
  Stack(const Stack& other);
  Stack& operator=(const Stack& other);
  ~Stack();

  bool isEmpty() const;
  void push(const string& value);
  bool pop();
  string toString() const;
  void print() const;

  bool serialize(const string& filename) const override;
  bool deserialize(const string& filename) override;
};

#endif
