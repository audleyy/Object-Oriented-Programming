#include "cuckoo.h"

#include <utility>

using namespace std;

Cuckoo::Cuckoo() : Cuckoo(2, 1) {}

Cuckoo::Cuckoo(size_t capacity, size_t seed)
  : capacity(capacity), size(0), seed(seed), filter(capacity * 16),
    first(new Cell[capacity * 2]{}), second(first + capacity) {}

Cuckoo::Cuckoo(const Cuckoo& other) : Cuckoo(other.capacity, other.seed) {
  for (size_t i = 0; i < capacity; ++i) {
    first[i] = other.first[i];
    second[i] = other.second[i];

    if (first[i].occupied) filter.add(first[i].key);
    if (second[i].occupied) filter.add(second[i].key);
  }

  size = other.size;
}

Cuckoo& Cuckoo::operator=(const Cuckoo& other) {
  if (this == &other) return *this;

  Cuckoo copy(other);

  size_t oldCapacity = capacity;
  size_t oldSize = size;
  size_t oldSeed = seed;

  this->capacity = other.capacity;
  this->size = other.size;
  this->seed = other.seed;

  copy.capacity = oldCapacity;
  copy.size = oldSize;
  copy.seed = oldSeed;

  filter.swapWith(copy.filter);
  swap(first, copy.first);
  swap(second, copy.second);

  return *this;
}

Cuckoo::~Cuckoo() {
  delete[] first;
}

void Cuckoo::swapWith(Cuckoo& other) {
  swap(capacity, other.capacity);
  swap(size, other.size);
  swap(seed, other.seed);
  filter.swapWith(other.filter);
  swap(first, other.first);
  swap(second, other.second);
}

size_t Cuckoo::doubledCapacity(size_t capacity) const {
  size_t bitCount = capacity * 32;

  if (bitCount / 32 != capacity) return 0;

  return capacity * 2;
}

size_t Cuckoo::hashIndex(const string& key, bool firstTable) const {
  size_t prime = 1000000007;
  size_t multiplier = ((seed % prime) + (firstTable ? 31 : 32)) % prime;
  size_t hash = 0;

  for (unsigned char symbol : key) {
    hash = (hash * multiplier + symbol) % prime;
  }

  return hash % capacity;
}

Cuckoo::Cell* Cuckoo::findCell(const string& key) const {
  if (!filter.mightContain(key)) return nullptr;

  Cell& firstCell = first[hashIndex(key, true)];

  if (firstCell.occupied && firstCell.key == key) return &firstCell;

  Cell& secondCell = second[hashIndex(key, false)];

  if (secondCell.occupied && secondCell.key == key) return &secondCell;

  return nullptr;
}

bool Cuckoo::contains(const string& key) const {
  return findCell(key) != nullptr;
}

string Cuckoo::get(const string& key) const {
  const Cell* cell = findCell(key);

  if (cell == nullptr) return {};

  return cell->value;
}

bool Cuckoo::placeEntry(const string& key, const string& value) {
  string currentKey = key;
  string currentValue = value;

  Cell* visited[32];
  bool firstTable = true;

  for (size_t step = 0; step < 32; ++step) {
    Cell* cells = firstTable ? first : second;
    Cell& cell = cells[hashIndex(currentKey, firstTable)];
    cell.key.swap(currentKey);
    cell.value.swap(currentValue);

    if (!cell.occupied) {
      cell.occupied = true;

      return true;
    }

    visited[step] = &cell;
    firstTable = !firstTable;
  }

  for (size_t step = 32; step > 0; --step) {
    visited[step - 1]->key.swap(currentKey);
    visited[step - 1]->value.swap(currentValue);
  }

  return false;
}

bool Cuckoo::copyEntriesTo(Cuckoo& target) const {
  for (size_t i = 0; i < capacity; ++i) {
    if (first[i].occupied && !target.placeEntry(first[i].key, first[i].value)) return false;
    if (second[i].occupied && !target.placeEntry(second[i].key, second[i].value)) return false;
  }

  return true;
}

bool Cuckoo::rebuild(size_t newCapacity, const string& key, const string& value) {
  size_t newSeed = seed + 2;

  for (int attempt = 1; attempt <= 16 && newCapacity != 0; ++attempt) {
    Cuckoo next(newCapacity, newSeed);

    if (copyEntriesTo(next) && next.placeEntry(key, value)) {
      next.size = size + 1;

      for (size_t i = 0; i < next.capacity; ++i) {
        if (next.first[i].occupied) next.filter.add(next.first[i].key);
        if (next.second[i].occupied) next.filter.add(next.second[i].key);
      }

      swapWith(next);

      return true;
    }

    newSeed += 2;

    if (attempt < 16 && attempt % 4 == 0) {
      newCapacity = doubledCapacity(newCapacity);
    }
  }

  return false;
}

bool Cuckoo::add(const string& key, const string& value) {
  Cell* cell = findCell(key);

  if (cell != nullptr) {
    cell->value = value;

    return true;
  }

  if (size + 1 > capacity * 4 / 5) {
    return rebuild(doubledCapacity(capacity), key, value);
  }

  if (!placeEntry(key, value)) return rebuild(capacity, key, value);

  ++size;
  filter.add(key);

  return true;
}

bool Cuckoo::remove(const string& key) {
  if (!filter.mightContain(key)) return false;

  Cell* cell = &first[hashIndex(key, true)];

  if (!cell->occupied || cell->key != key) {
    cell = &second[hashIndex(key, false)];

    if (!cell->occupied || cell->key != key) return false;
  }

  cell->key.clear();
  cell->value.clear();
  cell->occupied = false;
  --size;

  return true;
}
