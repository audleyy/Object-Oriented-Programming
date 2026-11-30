#ifndef LAB3_QUEUE_H
#define LAB3_QUEUE_H

#include <string>

using std::string;

class Queue {
private:
  struct Node {
    string value;
    Node* next;
  };

  Node* head;
  Node* tail;

public:
  Queue();
  Queue(const Queue& other);
  Queue& operator=(const Queue& other);
  ~Queue();

  void enqueue(const string& value);
  bool dequeue();
  void print() const;
};

#endif
