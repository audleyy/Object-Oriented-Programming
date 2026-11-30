#ifndef LAB3_STACK_H
#define LAB3_STACK_H

#include <string>

using std::string;

class Stack {
private:
  struct Node {
    string value;
    Node* next;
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
  void print() const;
};

#endif
