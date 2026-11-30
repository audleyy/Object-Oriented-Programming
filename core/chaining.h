#ifndef LAB3_CHAINING_H
#define LAB3_CHAINING_H

#include "bloom.h"
#include "hashTable.h"

using namespace std;

class Chaining : public IHashTable {
private:
  struct Node {
    string key;
    string value;
    Node* next = nullptr;
  };

  explicit Chaining(size_t capacity);
  size_t hashIndex(const string& key, size_t capacity) const;
  Node* findNode(const string& key) const;
  bool rehash();
  void swapWith(Chaining& other);

  size_t capacity;
  size_t size;
  BloomFilter filter;
  Node** buckets;

public:
  Chaining();
  Chaining(const Chaining& other);
  Chaining& operator=(const Chaining& other);
  ~Chaining() override;

  bool add(const string& key, const string& value) override;
  string get(const string& key) const override;
  bool contains(const string& key) const override;
  bool remove(const string& key) override;

  bool serialize(const string& filename) const override;
  bool deserialize(const string& filename) override;
};

#endif
