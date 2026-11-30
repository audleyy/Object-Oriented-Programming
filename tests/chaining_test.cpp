#include "chaining.h"
#include <catch2/catch_test_macros.hpp>
#include <string>

#include <fstream>

using namespace std;

TEST_CASE("Chaining: empty", "[chaining]") {
  Chaining table;

  REQUIRE(!table.contains("missing"));
  REQUIRE(!table.remove("missing"));
  REQUIRE(table.get("missing").empty());
}

TEST_CASE("Chaining: operations", "[chaining]") {
  Chaining table;

  for (int i = 0; i < 500; ++i) {
    REQUIRE(table.add("key" + to_string(i), "value" + to_string(i)));
  }

  for (int i = 0; i < 500; ++i) {
    string key = "key" + to_string(i);

    REQUIRE(table.contains(key));
    REQUIRE(table.get(key) == "value" + to_string(i));
    REQUIRE(table.add(key, "updated" + to_string(i)));
    REQUIRE(table.get(key) == "updated" + to_string(i));

    if (i % 2 == 0) {
      REQUIRE(table.remove(key));
      REQUIRE(!table.contains(key));
    }
  }

  for (int i = 0; i < 500; ++i) {
    REQUIRE(table.contains("key" + to_string(i)) == (i % 2 != 0));
    if (i % 2 != 0) REQUIRE(table.get("key" + to_string(i)) == "updated" + to_string(i));
  }
}

TEST_CASE("Chaining: copy", "[chaining]") {
  Chaining table;

  REQUIRE(table.add("key1", "original"));

  Chaining clone(table);

  REQUIRE(clone.get("key1") == "original");
  REQUIRE(clone.add("key1", "changed"));
  REQUIRE(table.get("key1") == "original");
  REQUIRE(clone.remove("key1"));
  REQUIRE(!clone.contains("key1"));
  REQUIRE(table.contains("key1"));
  clone = table;

  REQUIRE(clone.contains("key1"));
  REQUIRE(clone.get("key1") == "original");
}

TEST_CASE("Chaining: collision", "[chaining]") {
  Chaining collision;

  REQUIRE(collision.add("a", "first"));
  REQUIRE(collision.add("e", "second"));
  REQUIRE(collision.remove("a"));
  REQUIRE(collision.contains("e"));
  REQUIRE(collision.get("e") == "second");
  REQUIRE(!collision.contains("a"));
}

TEST_CASE("Chaining: serialization", "[serialization]") {
  Chaining table;

  REQUIRE(table.add("alpha beta", "value with spaces"));
  REQUIRE(table.add("строка\nnext", "значение\nnext"));
  REQUIRE(table.add("", ""));

  string filename = "build/chaining.bin";

  REQUIRE(table.serialize(filename));

  Chaining restored;
  REQUIRE(restored.add("old", "old value"));

  REQUIRE(restored.deserialize(filename));

  REQUIRE(restored.contains("alpha beta"));
  REQUIRE(restored.get("alpha beta") == "value with spaces");
  REQUIRE(restored.contains("строка\nnext"));
  REQUIRE(restored.get("строка\nnext") == "значение\nnext");
  REQUIRE(restored.contains(""));
  REQUIRE(restored.get("").empty());
  REQUIRE(!restored.contains("old"));

  REQUIRE(!restored.deserialize("build/missing-chaining/file.bin"));
  REQUIRE(restored.contains("alpha beta"));
  REQUIRE(restored.get("alpha beta") == "value with spaces");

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
  REQUIRE(restored.get("alpha beta") == "value with spaces");

  ofstream damaged(filename, ios::binary);
  damaged << "invalid";
  damaged.close();

  REQUIRE(!restored.deserialize(filename));
  REQUIRE(restored.contains("alpha beta"));
  REQUIRE(restored.get("alpha beta") == "value with spaces");

  Chaining empty;

  REQUIRE(empty.serialize(filename));
  REQUIRE(restored.deserialize(filename));
  REQUIRE(!restored.contains("alpha beta"));

  REQUIRE(table.serialize(filename));
}
