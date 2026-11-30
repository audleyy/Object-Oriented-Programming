#include "chaining.h"

#include <utility>

using namespace std;

Chaining::Chaining() : Chaining(4) {}

Chaining::Chaining(size_t capacity)
  : capacity(capacity), size(0), filter(capacity * 16), buckets(new Node*[capacity]{}) {}

Chaining::Chaining(const Chaining& other) : Chaining(other.capacity) {
  for (size_t i = 0; i < capacity; ++i) {
    for (const Node* node = other.buckets[i]; node != nullptr; node = node->next) {
      buckets[i] = new Node{node->key, node->value, buckets[i]};
      filter.add(node->key);
    }
  }

  size = other.size;
}

Chaining& Chaining::operator=(const Chaining& other) {
  if (this == &other) return *this;

  Chaining copy(other);

  size_t oldCapacity = capacity;
  size_t oldSize = size;

  this->capacity = other.capacity;
  this->size = other.size;

  copy.capacity = oldCapacity;
  copy.size = oldSize;

  filter.swapWith(copy.filter);
  swap(buckets, copy.buckets);

  return *this;
}

Chaining::~Chaining() {
  for (size_t i = 0; i < capacity; ++i) {
    Node* current = buckets[i];

    while (current != nullptr) {
      Node* next = current->next;
      delete current;
      current = next;
    }
  }

  delete[] buckets;
}

void Chaining::swapWith(Chaining& other) {
  swap(capacity, other.capacity);
  swap(size, other.size);
  filter.swapWith(other.filter);
  swap(buckets, other.buckets);
}

size_t Chaining::hashIndex(const string& key, size_t capacity) const {
  size_t hash = 0;

  for (unsigned char symbol : key) hash = hash * 31 + symbol;

  return hash % capacity;
}

Chaining::Node* Chaining::findNode(const string& key) const {
  if (!filter.mightContain(key)) return nullptr;

  Node* current = buckets[hashIndex(key, capacity)];

  while (current != nullptr) {
    if (current->key == key) return current;

    current = current->next;
  }

  return nullptr;
}

bool Chaining::contains(const string& key) const {
  return findNode(key) != nullptr;
}

string Chaining::get(const string& key) const {
  const Node* node = findNode(key);

  if (node == nullptr) return {};

  return node->value;
}

bool Chaining::rehash() {
  size_t bitCount = capacity * 32;

  if (bitCount / 32 != capacity) return false;

  Chaining expanded(capacity * 2);

  for (size_t i = 0; i < capacity; ++i) {
    while (buckets[i] != nullptr) {
      Node* node = buckets[i];

      buckets[i] = node->next;
      size_t index = hashIndex(node->key, expanded.capacity);

      node->next = expanded.buckets[index];
      expanded.buckets[index] = node;
      expanded.filter.add(node->key);
    }
  }

  expanded.size = size;
  swapWith(expanded);

  return true;
}

bool Chaining::add(const string& key, const string& value) {
  Node* node = findNode(key);

  if (node != nullptr) {
    node->value = value;

    return true;
  }

  if (size + 1 > capacity * 3 / 4 && !rehash()) return false;

  size_t index = hashIndex(key, capacity);

  buckets[index] = new Node{key, value, buckets[index]};
  ++size;
  filter.add(key);

  return true;
}

bool Chaining::remove(const string& key) {
  if (!filter.mightContain(key)) return false;

  size_t index = hashIndex(key, capacity);
  Node* previous = nullptr;
  Node* current = buckets[index];

  while (current != nullptr && current->key != key) {
    previous = current;
    current = current->next;
  }

  if (current == nullptr) return false;
  if (previous == nullptr) {
    buckets[index] = current->next;
  } else {
    previous->next = current->next;
  }

  delete current;
  --size;

  return true;
}
