#include "array.h"
#include <catch2/catch_test_macros.hpp>
#include <string>

#include <fstream>

using namespace std;

TEST_CASE("Array: empty", "[array]") {
  Array array;
  Array emptyCopy(array);

  REQUIRE(emptyCopy.length() == 0);

  array.pushIndex(0, "x");

  REQUIRE(array.length() == 0);
}

TEST_CASE("Array: operations", "[array]") {
  Array array;

  array.pushBack("a");
  array.pushBack("c");
  array.pushIndex(1, "b");
  array.pushIndex(3, "ignored");

  REQUIRE(array.length() == 3);
  REQUIRE(array.get(0) == "a");
  REQUIRE(array.get(1) == "b");
  REQUIRE(array.get(2) == "c");
  REQUIRE(array.get(-1) == "");
  REQUIRE(array.get(3) == "");
  REQUIRE(array.toString() == "a b c \n");

  array.print();
}

TEST_CASE("Array: copy", "[array]") {
  Array array;

  array.pushBack("a");
  array.pushBack("b");
  array.pushBack("c");

  Array clone(array);
  clone.replace(0, "z");
  clone.replace(-1, "ignored");
  clone.remove(1);

  REQUIRE(array.get(0) == "a");
  REQUIRE(array.length() == 3);
  REQUIRE(clone.get(0) == "z");
  REQUIRE(clone.get(1) == "c");

  clone = array;
  clone.remove(0);
  clone.remove(0);
  clone.remove(0);
  clone.remove(0);

  REQUIRE(clone.length() == 0);
}

TEST_CASE("Array: serialization", "[serialization]") {
  Array array;

  array.pushBack("alpha beta");
  array.pushBack("строка\nnext");
  array.pushBack("");

  string filename = "build/array.bin";

  REQUIRE(array.serialize(filename));

  Array restored;
  restored.pushBack("old");

  REQUIRE(restored.deserialize(filename));

  REQUIRE(restored.toString() == array.toString());
  REQUIRE(restored.length() == 3);
  REQUIRE(restored.get(1) == "строка\nnext");
  REQUIRE(restored.get(2) == "");

  REQUIRE(!restored.deserialize("build/missing-array/file.bin"));
  REQUIRE(restored.toString() == array.toString());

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
  REQUIRE(restored.toString() == array.toString());

  ofstream damaged(filename, ios::binary);
  damaged << "invalid";
  damaged.close();

  REQUIRE(!restored.deserialize(filename));
  REQUIRE(restored.toString() == array.toString());

  Array empty;

  REQUIRE(empty.serialize(filename));
  REQUIRE(restored.deserialize(filename));
  REQUIRE(restored.toString() == "\n");

  REQUIRE(array.serialize(filename));
}
