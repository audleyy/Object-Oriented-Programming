#include "queue.h"

#include <iostream>
#include <utility>

using namespace std;

Queue::Queue() : head(nullptr), tail(nullptr) {}

Queue::Queue(const Queue& other) : Queue() {
  for (const Node* current = other.head; current != nullptr; current = current->next) {
    enqueue(current->value);
  }
}

Queue& Queue::operator=(const Queue& other) {
  if (this == &other) return *this;

  Queue copy(other);
  swap(head, copy.head);
  swap(tail, copy.tail);

  return *this;
}

Queue::~Queue() {
  while (head != nullptr) dequeue();
}

void Queue::enqueue(const string& value) {
  Node* newNode = new Node{value, nullptr};

  if (tail == nullptr) {
    head = newNode;
  } else {
    tail->next = newNode;
  }

  tail = newNode;
}

bool Queue::dequeue() {
  if (head == nullptr) return false;

  Node* toDelete = head;

  head = head->next;

  if (head == nullptr) tail = nullptr;

  delete toDelete;

  return true;
}

string Queue::toString() const {
  string result;

  for (const Node* current = head; current != nullptr; current = current->next) {
    result += current->value + ' ';
  }

  return result + '\n';
}

void Queue::print() const {
  cout << toString();
}
