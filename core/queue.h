#ifndef LAB3_QUEUE_H
#define LAB3_QUEUE_H

#include <string>
#include "serializable.h"

using namespace std;

class Queue : public ISerializable {
private:
  struct Node {
    string value;
    Node* next = nullptr;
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
  string toString() const;
  void print() const;

  bool serialize(const string& filename) const override;
  bool deserialize(const string& filename) override;
};

#endif
