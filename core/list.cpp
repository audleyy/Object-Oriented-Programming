#include "list.h"

#include <iostream>
#include <utility>

using namespace std;

List::List() : head(nullptr), tail(nullptr) {}

List::List(const List& other) : List() {
  for (const Node* current = other.head; current != nullptr; current = current->next) {
    addTail(current->value);
  }
}

List& List::operator=(const List& other) {
  if (this == &other) return *this;

  List copy(other);
  swap(head, copy.head);
  swap(tail, copy.tail);

  return *this;
}

List::~List() {
  while (head != nullptr) delHead();
}

List::Node* List::findNode(const string& value) const {
  for (Node* current = head; current != nullptr; current = current->next) {
    if (current->value == value) return current;
  }

  return nullptr;
}

void List::insertBetween(Node* previous, Node* next, const string& value) {
  Node* node = new Node{value, next, previous};

  if (previous != nullptr) {
    previous->next = node;
  } else {
    head = node;
  }

  if (next != nullptr) {
    next->prev = node;
  } else {
    tail = node;
  }
}

void List::addHead(const string& value) {
  insertBetween(nullptr, head, value);
}

void List::addTail(const string& value) {
  insertBetween(tail, nullptr, value);
}

bool List::addBefore(const string& target, const string& value) {
  Node* node = findNode(target);

  if (node == nullptr) return false;

  insertBetween(node->prev, node, value);

  return true;
}

bool List::addAfter(const string& target, const string& value) {
  Node* node = findNode(target);

  if (node == nullptr) return false;

  insertBetween(node, node->next, value);

  return true;
}

void List::deleteNode(Node* node) {
  if (node->prev != nullptr) {
    node->prev->next = node->next;
  } else {
    head = node->next;
  }

  if (node->next != nullptr) {
    node->next->prev = node->prev;
  } else {
    tail = node->prev;
  }

  delete node;
}

bool List::delHead() {
  if (head == nullptr) return false;

  deleteNode(head);

  return true;
}

bool List::delTail() {
  if (tail == nullptr) return false;

  deleteNode(tail);

  return true;
}

bool List::delBefore(const string& target) {
  Node* node = findNode(target);

  if (node == nullptr || node->prev == nullptr) return false;

  deleteNode(node->prev);

  return true;
}

bool List::delAfter(const string& target) {
  Node* node = findNode(target);

  if (node == nullptr || node->next == nullptr) return false;

  deleteNode(node->next);

  return true;
}

bool List::delCurrent(const string& target) {
  Node* node = findNode(target);

  if (node == nullptr) return false;

  deleteNode(node);

  return true;
}

string List::toString() const {
  string result;

  for (const Node* current = head; current != nullptr; current = current->next) {
    result += current->value + ' ';
  }

  return result + '\n';
}

void List::printRegular() const {
  cout << toString();
}

string List::toReverseString() const {
  string result;

  for (const Node* current = tail; current != nullptr; current = current->prev) {
    result += current->value + ' ';
  }

  return result + '\n';
}

void List::printReverse() const {
  cout << toReverseString();
}

string List::indexString(int index) const {
  if (index < 0) return "";

  const Node* current = head;

  for (int i = 0; i < index && current != nullptr; ++i) {
    current = current->next;
  }

  if (current == nullptr) return "";

  return current->value + '\n';
}

void List::printIndex(int index) const {
  cout << indexString(index);
}
