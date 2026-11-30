#include "array.h"
#include "forwardList.h"
#include "list.h"
#include "stack.h"
#include "queue.h"
#include "BRTree.h"
#include "chaining.h"
#include "cuckoo.h"
#include "bloom.h"

#include <fstream>
#include <cstdio>
#include <cstring>
#include <utility>

using namespace std;

static bool writeNumber(ostream& file, size_t number) {
  char bytes[sizeof(number)];
  memcpy(bytes, &number, sizeof(number));

  file.write(bytes, sizeof(number));

  return file.good();
}

static bool readNumber(istream& file, size_t& number) {
  char bytes[sizeof(number)];

  if (!file.read(bytes, sizeof(number))) return false;

  memcpy(&number, bytes, sizeof(number));

  return true;
}

static bool writeValue(ostream& file, int value) {
  char bytes[sizeof(value)];
  memcpy(bytes, &value, sizeof(value));

  file.write(bytes, sizeof(value));

  return file.good();
}

static bool readValue(istream& file, int& value) {
  char bytes[sizeof(value)];

  if (!file.read(bytes, sizeof(value))) return false;

  memcpy(&value, bytes, sizeof(value));

  return true;
}

static bool hasBytes(istream& file, size_t count) {
  streampos current = file.tellg();

  if (current < 0) return false;

  file.seekg(0, ios::end);
  streampos end = file.tellg();
  file.seekg(current);

  if (!file.good() || end < current) return false;

  size_t remaining = end - current;

  return count <= remaining;
}

static bool writeString(ostream& file, const string& value) {
  if (!writeNumber(file, value.size())) return false;

  file.write(value.data(), value.size());

  return file.good();
}

static bool readString(istream& file, string& value) {
  size_t length;

  if (!readNumber(file, length) || !hasBytes(file, length)) return false;

  value.resize(length);

  if (length != 0) file.read(&value[0], length);

  return file.good();
}

static bool writeHeader(ostream& file, const string& type, size_t count) {
  if (!writeString(file, "LAB3-2")) return false;
  if (!writeString(file, type)) return false;

  return writeNumber(file, count);
}

static bool readHeader(ifstream& file, const string& type, size_t& count) {
  if (!file.is_open()) return false;

  string magic;
  string name;

  if (!readString(file, magic) || magic != "LAB3-2") return false;
  if (!readString(file, name) || name != type) return false;
  if (!readNumber(file, count)) return false;

  return hasBytes(file, count);
}

static bool finishWrite(ofstream& file) {
  file.close();

  return !file.fail();
}

static bool finishRead(istream& file) {
  return file.peek() == EOF && file.eof() && !file.bad();
}

bool Array::serialize(const string& filename) const {
  ofstream file(filename, ios::binary);

  if (!file.is_open() || !writeHeader(file, "array", size)) return false;

  for (int i = 0; i < size; ++i) {
    if (!writeString(file, data[i])) return false;
  }

  return finishWrite(file);
}

bool Array::deserialize(const string& filename) {
  ifstream file(filename, ios::binary);
  size_t count;

  if (!readHeader(file, "array", count)) return false;

  int length = count;
  size_t checkedLength = length;

  if (length < 0 || checkedLength != count) return false;

  size_t bytes = count * sizeof(size_t);

  if (bytes / sizeof(size_t) != count || !hasBytes(file, bytes)) return false;

  Array restored;

  if (count != 0) restored.data = new string[count];

  restored.size = length;

  for (size_t i = 0; i < count; ++i) {
    if (!readString(file, restored.data[i])) return false;
  }

  if (!finishRead(file)) return false;

  swap(data, restored.data);
  swap(size, restored.size);

  return true;
}

bool ForwardList::serialize(const string& filename) const {
  size_t count = 0;

  for (const Node* node = head; node != nullptr; node = node->next) ++count;

  ofstream file(filename, ios::binary);

  if (!file.is_open() || !writeHeader(file, "forwardList", count)) return false;

  for (const Node* node = head; node != nullptr; node = node->next) {
    if (!writeString(file, node->value)) return false;
  }

  return finishWrite(file);
}

bool ForwardList::deserialize(const string& filename) {
  ifstream file(filename, ios::binary);
  size_t count;

  if (!readHeader(file, "forwardList", count)) return false;

  ForwardList restored;
  Node* last = nullptr;

  for (size_t i = 0; i < count; ++i) {
    string value;

    if (!readString(file, value)) return false;

    Node* node = new Node{value, nullptr};

    if (last == nullptr) restored.head = node;
    else last->next = node;
    last = node;
  }

  if (!finishRead(file)) return false;

  swap(head, restored.head);

  return true;
}

bool List::serialize(const string& filename) const {
  size_t count = 0;

  for (const Node* node = head; node != nullptr; node = node->next) ++count;

  ofstream file(filename, ios::binary);

  if (!file.is_open() || !writeHeader(file, "list", count)) return false;

  for (const Node* node = head; node != nullptr; node = node->next) {
    if (!writeString(file, node->value)) return false;
  }

  return finishWrite(file);
}

bool List::deserialize(const string& filename) {
  ifstream file(filename, ios::binary);
  size_t count;

  if (!readHeader(file, "list", count)) return false;

  List restored;

  for (size_t i = 0; i < count; ++i) {
    string value;

    if (!readString(file, value)) return false;

    restored.addTail(value);
  }

  if (!finishRead(file)) return false;

  swap(head, restored.head);
  swap(tail, restored.tail);

  return true;
}

bool Stack::serialize(const string& filename) const {
  size_t count = 0;

  for (const Node* node = head; node != nullptr; node = node->next) ++count;

  ofstream file(filename, ios::binary);

  if (!file.is_open() || !writeHeader(file, "stack", count)) return false;

  for (const Node* node = head; node != nullptr; node = node->next) {
    if (!writeString(file, node->value)) return false;
  }

  return finishWrite(file);
}

bool Stack::deserialize(const string& filename) {
  ifstream file(filename, ios::binary);
  size_t count;

  if (!readHeader(file, "stack", count)) return false;

  Stack restored;
  Node* last = nullptr;

  for (size_t i = 0; i < count; ++i) {
    string value;

    if (!readString(file, value)) return false;

    Node* node = new Node{value, nullptr};

    if (last == nullptr) restored.head = node;
    else last->next = node;
    last = node;
  }

  if (!finishRead(file)) return false;

  swap(head, restored.head);

  return true;
}

bool Queue::serialize(const string& filename) const {
  size_t count = 0;

  for (const Node* node = head; node != nullptr; node = node->next) ++count;

  ofstream file(filename, ios::binary);

  if (!file.is_open() || !writeHeader(file, "queue", count)) return false;

  for (const Node* node = head; node != nullptr; node = node->next) {
    if (!writeString(file, node->value)) return false;
  }

  return finishWrite(file);
}

bool Queue::deserialize(const string& filename) {
  ifstream file(filename, ios::binary);
  size_t count;

  if (!readHeader(file, "queue", count)) return false;

  Queue restored;

  for (size_t i = 0; i < count; ++i) {
    string value;

    if (!readString(file, value)) return false;

    restored.enqueue(value);
  }

  if (!finishRead(file)) return false;

  swap(head, restored.head);
  swap(tail, restored.tail);

  return true;
}

bool Chaining::serialize(const string& filename) const {
  ofstream file(filename, ios::binary);

  if (!file.is_open() || !writeHeader(file, "chaining-kv", size)) return false;

  for (size_t i = 0; i < capacity; ++i) {
    for (const Node* node = buckets[i]; node != nullptr; node = node->next) {
      if (!writeString(file, node->key) || !writeString(file, node->value)) return false;
    }
  }

  return finishWrite(file);
}

bool Chaining::deserialize(const string& filename) {
  ifstream file(filename, ios::binary);
  size_t count;

  if (!readHeader(file, "chaining-kv", count)) return false;

  Chaining restored;

  for (size_t i = 0; i < count; ++i) {
    string key;
    string value;

    if (!readString(file, key) || !readString(file, value)) return false;
    if (restored.contains(key) || !restored.add(key, value)) return false;
  }

  if (!finishRead(file)) return false;

  swapWith(restored);

  return true;
}

bool BloomFilter::serialize(const string& filename) const {
  ofstream file(filename, ios::binary);

  if (!file.is_open() || !writeHeader(file, "bloom", bitCount)) return false;

  for (size_t i = 0; i < bitCount; ++i) file.put(bits[i] ? 1 : 0);

  return finishWrite(file);
}

bool BloomFilter::deserialize(const string& filename) {
  ifstream file(filename, ios::binary);
  size_t count;

  if (!readHeader(file, "bloom", count)) return false;

  BloomFilter restored(count);

  for (size_t i = 0; i < count; ++i) {
    int bit = file.get();

    if (bit != 0 && bit != 1) return false;

    restored.bits[i] = bit == 1;
  }

  if (!finishRead(file)) return false;

  swapWith(restored);

  return true;
}

bool RedBlackTree::writeSubtree(ostream& file, const Node* node) const {
  if (node == nullptr) return writeNumber(file, 0);

  if (!writeNumber(file, node->isRed ? 1 : 2)) return false;
  if (!writeValue(file, node->value)) return false;

  return writeSubtree(file, node->left) && writeSubtree(file, node->right);
}

bool RedBlackTree::readSubtree(istream& file, Node*& node, int depth) {
  size_t color;

  if (depth > 64 || !readNumber(file, color) || color > 2) return false;
  if (color == 0) return true;

  int value;

  if (!readValue(file, value)) return false;

  node = new Node{value, color == 1, nullptr, nullptr};

  return readSubtree(file, node->left, depth + 1) && readSubtree(file, node->right, depth + 1);
}

bool RedBlackTree::serialize(const string& filename) const {
  ofstream file(filename, ios::binary);

  if (!file.is_open() || !writeHeader(file, "tree", 0)) return false;
  if (!writeSubtree(file, root)) return false;

  return finishWrite(file);
}

bool RedBlackTree::deserialize(const string& filename) {
  ifstream file(filename, ios::binary);
  size_t count;

  if (!readHeader(file, "tree", count) || count != 0) return false;

  RedBlackTree restored;

  if (!restored.readSubtree(file, restored.root, 0) || !restored.valid() || !finishRead(file)) return false;

  swap(root, restored.root);

  return true;
}

bool Cuckoo::serialize(const string& filename) const {
  ofstream file(filename, ios::binary);

  if (!file.is_open() || !writeHeader(file, "cuckoo-kv", capacity)) return false;
  if (!writeNumber(file, seed)) return false;

  for (size_t i = 0; i < capacity; ++i) {
    file.put(first[i].occupied ? 1 : 0);

    if (first[i].occupied && (!writeString(file, first[i].key) || !writeString(file, first[i].value))) return false;

    file.put(second[i].occupied ? 1 : 0);

    if (second[i].occupied && (!writeString(file, second[i].key) || !writeString(file, second[i].value))) return false;
  }

  return finishWrite(file);
}

bool Cuckoo::deserialize(const string& filename) {
  ifstream file(filename, ios::binary);
  size_t count;
  size_t savedSeed;

  if (!readHeader(file, "cuckoo-kv", count) || count < 2 || (count & (count - 1)) != 0) return false;
  if (!readNumber(file, savedSeed)) return false;

  size_t bytes = count * 2;
  size_t bitCount = count * 16;

  if (bytes / 2 != count || bitCount / 16 != count || !hasBytes(file, bytes)) return false;

  Cuckoo restored(count, savedSeed);

  for (size_t i = 0; i < count; ++i) {
    for (int table = 0; table < 2; ++table) {
      int occupied = file.get();

      if (occupied == 0) continue;
      if (occupied != 1) return false;

      string key;
      string value;

      if (!readString(file, key) || !readString(file, value)) return false;
      if (restored.hashIndex(key, table == 0) != i || restored.contains(key)) return false;

      Cell* cells = table == 0 ? restored.first : restored.second;

      cells[i] = {key, value, true};
      restored.filter.add(key);
      ++restored.size;
    }
  }

  if (restored.size > restored.capacity * 4 / 5 || !finishRead(file)) return false;

  swapWith(restored);

  return true;
}
