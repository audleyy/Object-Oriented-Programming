#include "cuckoo.h"
#include <catch2/catch_test_macros.hpp>
#include <string>

#include <fstream>

using namespace std;

TEST_CASE("Cuckoo: empty", "[cuckoo]") {
  Cuckoo table;

  REQUIRE(!table.contains("missing"));
  REQUIRE(!table.remove("missing"));
}

TEST_CASE("Cuckoo: operations", "[cuckoo]") {
  Cuckoo table;

  for (int i = 0; i < 500; ++i) {
    REQUIRE(table.add("key" + to_string(i)));
  }

  for (int i = 0; i < 500; ++i) {
    string key = "key" + to_string(i);

    REQUIRE(table.contains(key));
    REQUIRE(!table.add(key));

    if (i % 2 == 0) {
      REQUIRE(table.remove(key));
      REQUIRE(!table.contains(key));
    }
  }

  for (int i = 0; i < 500; ++i) {
    REQUIRE(table.contains("key" + to_string(i)) == (i % 2 != 0));
  }
}

TEST_CASE("Cuckoo: copy", "[cuckoo]") {
  Cuckoo table;

  REQUIRE(table.add("key1"));

  Cuckoo clone(table);

  REQUIRE(clone.remove("key1"));
  REQUIRE(!clone.contains("key1"));
  REQUIRE(table.contains("key1"));
  clone = table;

  REQUIRE(clone.contains("key1"));
}

TEST_CASE("Cuckoo: collision", "[cuckoo]") {
  Cuckoo collision;

  REQUIRE(collision.add(""));
  REQUIRE(collision.add(string(1, '\0')));
  REQUIRE(!collision.add(string(2, '\0')));
  REQUIRE(collision.contains(""));
  REQUIRE(collision.contains(string(1, '\0')));
  REQUIRE(!collision.contains(string(2, '\0')));
}

TEST_CASE("Cuckoo: serialization", "[serialization]") {
  Cuckoo table;

  table.add("alpha beta");
  table.add("строка\nnext");
  table.add("");

  string filename = "build/cuckoo.bin";

  REQUIRE(table.serialize(filename));

  Cuckoo restored;
  restored.add("old");

  REQUIRE(restored.deserialize(filename));

  REQUIRE(restored.contains("alpha beta"));
  REQUIRE(restored.contains("строка\nnext"));
  REQUIRE(restored.contains(""));
  REQUIRE(!restored.contains("old"));

  REQUIRE(!restored.deserialize("build/missing-cuckoo/file.bin"));
  REQUIRE(restored.contains("alpha beta"));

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
  REQUIRE(restored.contains("alpha beta"));

  ofstream damaged(filename, ios::binary);
  damaged << "invalid";
  damaged.close();

  REQUIRE(!restored.deserialize(filename));
  REQUIRE(restored.contains("alpha beta"));

  Cuckoo empty;

  REQUIRE(empty.serialize(filename));
  REQUIRE(restored.deserialize(filename));
  REQUIRE(!restored.contains("alpha beta"));

  REQUIRE(table.serialize(filename));
}
