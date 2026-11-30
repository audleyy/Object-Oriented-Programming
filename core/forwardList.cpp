#include "forwardList.h"

#include <iostream>
#include <utility>

using namespace std;

ForwardList::ForwardList() : head(nullptr) {}

ForwardList::ForwardList(const ForwardList& other) : ForwardList() {
  Node* last = nullptr;

  for (const Node* current = other.head; current != nullptr; current = current->next) {
    Node* node = new Node{current->value, nullptr};

    if (last == nullptr) {
      head = node;
    } else {
      last->next = node;
    }

    last = node;
  }
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
  if (this == &other) return *this;

  ForwardList copy(other);
  swap(head, copy.head);

  return *this;
}

ForwardList::~ForwardList() {
  while (head != nullptr) deleteHead();
}

ForwardList::Node* ForwardList::findNode(const string& value) const {
  for (Node* current = head; current != nullptr; current = current->next) {
    if (current->value == value) return current;
  }

  return nullptr;
}

ForwardList::Node* ForwardList::findPrevious(const Node* node) const {
  for (Node* current = head; current != nullptr; current = current->next) {
    if (current->next == node) return current;
  }

  return nullptr;
}

void ForwardList::addToHead(const string& value) {
  Node* newNode = new Node{value, nullptr};

  newNode->next = head;
  head = newNode;
}

void ForwardList::addToTail(const string& value) {
  Node* last = findPrevious(nullptr);

  if (last == nullptr) {
    addToHead(value);
  } else {
    last->next = new Node{value, nullptr};
  }
}

bool ForwardList::addBefore(const string& target, const string& value) {
  Node* node = findNode(target);

  if (node == nullptr) return false;

  if (node == head) {
    addToHead(value);
  } else {
    findPrevious(node)->next = new Node{value, node};
  }

  return true;
}

bool ForwardList::addAfter(const string& target, const string& value) {
  Node* node = findNode(target);

  if (node == nullptr) return false;

  node->next = new Node{value, node->next};

  return true;
}

bool ForwardList::deleteHead() {
  if (head == nullptr) return false;

  Node* toDelete = head;

  head = head->next;

  delete toDelete;

  return true;
}

bool ForwardList::deleteTail() {
  Node* last = findPrevious(nullptr);

  if (last == head) return deleteHead();

  findPrevious(last)->next = nullptr;

  delete last;

  return true;
}

bool ForwardList::deleteBefore(const string& target) {
  Node* node = findNode(target);

  if (node == nullptr || node == head) return false;

  Node* toDelete = findPrevious(node);

  if (toDelete == head) return deleteHead();

  findPrevious(toDelete)->next = node;

  delete toDelete;

  return true;
}

bool ForwardList::deleteAfter(const string& target) {
  Node* node = findNode(target);

  if (node == nullptr || node->next == nullptr) return false;

  Node* toDelete = node->next;

  node->next = toDelete->next;

  delete toDelete;

  return true;
}

bool ForwardList::deleteCurrent(const string& target) {
  Node* node = findNode(target);

  if (node == nullptr) return false;
  if (node == head) return deleteHead();

  findPrevious(node)->next = node->next;

  delete node;

  return true;
}

string ForwardList::toString() const {
  string result;

  for (const Node* current = head; current != nullptr; current = current->next) {
    result += current->value + ' ';
  }

  return result + '\n';
}

void ForwardList::printRegular() const {
  cout << toString();
}

string ForwardList::toReverseString() const {
  string result;

  appendReverse(head, result);

  return result + '\n';
}

void ForwardList::printReverse() const {
  cout << toReverseString();
}

void ForwardList::appendReverse(const Node* node, string& result) const {
  if (node == nullptr) return;

  appendReverse(node->next, result);
  result += node->value + ' ';
}

string ForwardList::indexString(int index) const {
  if (index < 0) return "";

  const Node* current = head;

  for (int i = 0; i < index && current != nullptr; ++i) {
    current = current->next;
  }

  if (current == nullptr) return "";

  return current->value + '\n';
}

void ForwardList::printIndex(int index) const {
  cout << indexString(index);
}
