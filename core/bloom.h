#ifndef LAB3_BLOOM_H
#define LAB3_BLOOM_H

#include <cstddef>
#include <string>
#include "serializable.h"

using namespace std;

class BloomFilter : public ISerializable {
private:
  void calculateHashes(const string& key, size_t& first, size_t& second) const;

  size_t bitCount;
  bool* bits;

public:
  explicit BloomFilter(size_t bitCount);
  BloomFilter(const BloomFilter& other);
  BloomFilter& operator=(const BloomFilter& other);
  ~BloomFilter();

  void swapWith(BloomFilter& other) noexcept;
  void add(const string& key);
  bool mightContain(const string& key) const;

  bool serialize(const string& filename) const override;
  bool deserialize(const string& filename) override;
};

#endif
