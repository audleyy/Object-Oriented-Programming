#include "stack.h"

#include <iostream>
#include <utility>

using namespace std;

Stack::Stack() : head(nullptr) {}

Stack::Stack(const Stack& other) : Stack() {
  Node* last = nullptr;

  for (const Node* current = other.head; current != nullptr; current = current->next) {
    Node* newNode = new Node{current->value, nullptr};

    if (last == nullptr) {
      head = newNode;
    } else {
      last->next = newNode;
    }

    last = newNode;
  }
}

Stack& Stack::operator=(const Stack& other) {
  if (this == &other) return *this;

  Stack copy(other);
  swap(head, copy.head);

  return *this;
}

Stack::~Stack() {
  while (!isEmpty()) pop();
}

bool Stack::isEmpty() const {
  return head == nullptr;
}

void Stack::push(const string& value) {
  Node* newNode = new Node{value, nullptr};

  newNode->next = head;
  head = newNode;
}

bool Stack::pop() {
  if (isEmpty()) return false;

  Node* toDelete = head;

  head = head->next;

  delete toDelete;

  return true;
}

string Stack::toString() const {
  string result;

  for (const Node* current = head; current != nullptr; current = current->next) {
    result += current->value + ' ';
  }

  return result + '\n';
}

void Stack::print() const {
  cout << toString();
}
