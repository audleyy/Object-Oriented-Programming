#include "bloom.h"

#include <utility>

using namespace std;

BloomFilter::BloomFilter(size_t bitCount) : bitCount(bitCount), bits(nullptr) {
  if (bitCount == 0) return;

  bits = new bool[bitCount]{};
}

BloomFilter::BloomFilter(const BloomFilter& other) : BloomFilter(other.bitCount) {
  for (size_t i = 0; i < bitCount; ++i) bits[i] = other.bits[i];
}

BloomFilter& BloomFilter::operator=(const BloomFilter& other) {
  if (this == &other) return *this;

  BloomFilter copy(other);
  swapWith(copy);

  return *this;
}

BloomFilter::~BloomFilter() {
  delete[] bits;
}

void BloomFilter::swapWith(BloomFilter& other) noexcept {
  swap(bitCount, other.bitCount);
  swap(bits, other.bits);
}

void BloomFilter::calculateHashes(const string& key, size_t& first, size_t& second) const {
  first = 0;
  second = 0;

  for (unsigned char symbol : key) {
    first = first * 31 + symbol;
    second = second * 37 + symbol;
  }
  first ^= first >> 16;
  second ^= second >> 16;
  second = second * 2 + 1;
}

void BloomFilter::add(const string& key) {
  if (bitCount == 0) return;

  size_t first, second;
  calculateHashes(key, first, second);

  for (size_t i = 0; i < 3; ++i) {
    bits[(first + i * second) % bitCount] = true;
  }
}

bool BloomFilter::mightContain(const string& key) const {
  if (bitCount == 0) return false;

  size_t first, second;
  calculateHashes(key, first, second);

  for (size_t i = 0; i < 3; ++i) {
    if (!bits[(first + i * second) % bitCount]) return false;
  }

  return true;
}
