#include "bloom.h"
#include <catch2/catch_test_macros.hpp>
#include <string>

#include <fstream>

using namespace std;

TEST_CASE("BloomFilter: empty", "[bloom]") {
  BloomFilter empty(0);
  empty.add("a");

  REQUIRE(!empty.mightContain("a"));
}

TEST_CASE("BloomFilter: operations", "[bloom]") {
  BloomFilter filter(128);

  REQUIRE(!filter.mightContain("a"));

  filter.add("a");

  REQUIRE(filter.mightContain("a"));
}

TEST_CASE("BloomFilter: copy", "[bloom]") {
  BloomFilter filter(128);
  filter.add("a");
  BloomFilter empty(0);

  BloomFilter clone(filter);

  REQUIRE(clone.mightContain("a"));
  empty = clone;

  REQUIRE(empty.mightContain("a"));

  clone.add("other");

  REQUIRE(clone.mightContain("other"));
  REQUIRE(!filter.mightContain("other"));
}

TEST_CASE("BloomFilter: serialization", "[serialization]") {
  BloomFilter filter(128);

  filter.add("alpha beta");
  filter.add("строка\nnext");
  filter.add("");

  string filename = "build/bloom.bin";

  REQUIRE(filter.serialize(filename));

  BloomFilter restored(128);
  restored.add("old");

  REQUIRE(restored.deserialize(filename));

  REQUIRE(restored.mightContain("alpha beta"));
  REQUIRE(restored.mightContain("строка\nnext"));
  REQUIRE(restored.mightContain(""));

  REQUIRE(!restored.deserialize("build/missing-bloom/file.bin"));
  REQUIRE(restored.mightContain("alpha beta"));

  ifstream original(filename, ios::binary);
  string bytes;
  char symbol;

  while (original.get(symbol)) bytes += symbol;
  original.close();

  REQUIRE(!bytes.empty());

  bytes.pop_back();
  ofstream truncated(filename, ios::binary);
  truncated.write(bytes.data(), bytes.size());
  truncated.close();

  REQUIRE(!restored.deserialize(filename));
  REQUIRE(restored.mightContain("alpha beta"));

  ofstream damaged(filename, ios::binary);
  damaged << "invalid";
  damaged.close();

  REQUIRE(!restored.deserialize(filename));
  REQUIRE(restored.mightContain("alpha beta"));

  BloomFilter empty(0);

  REQUIRE(empty.serialize(filename));
  REQUIRE(restored.deserialize(filename));
  REQUIRE(!restored.mightContain("alpha beta"));

  REQUIRE(filter.serialize(filename));
}
