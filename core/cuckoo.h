#ifndef LAB3_CUCKOO_H
#define LAB3_CUCKOO_H

#include "bloom.h"
#include "hashTable.h"

using namespace std;

class Cuckoo : public IHashTable {
private:
  struct Cell {
    string key;
    string value;
    bool occupied = false;
  };

  Cuckoo(size_t capacity, size_t seed);
  size_t doubledCapacity(size_t capacity) const;
  size_t hashIndex(const string& key, bool firstTable) const;
  Cell* findCell(const string& key) const;
  bool placeEntry(const string& key, const string& value);
  bool copyEntriesTo(Cuckoo& target) const;
  bool rebuild(size_t newCapacity, const string& key, const string& value);
  void swapWith(Cuckoo& other);

  size_t capacity;
  size_t size;
  size_t seed;
  BloomFilter filter;
  Cell* first;
  Cell* second;

public:
  Cuckoo();
  Cuckoo(const Cuckoo& other);
  Cuckoo& operator=(const Cuckoo& other);
  ~Cuckoo() override;

  bool add(const string& key, const string& value) override;
  string get(const string& key) const override;
  bool contains(const string& key) const override;
  bool remove(const string& key) override;

  bool serialize(const string& filename) const override;
  bool deserialize(const string& filename) override;
};

#endif
