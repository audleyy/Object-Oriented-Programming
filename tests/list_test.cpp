#include "list.h"
#include <catch2/catch_test_macros.hpp>
#include <string>

#include <fstream>

using namespace std;

TEST_CASE("List: empty", "[list]") {
  List list;

  REQUIRE(!list.delHead());
  REQUIRE(!list.delTail());
  REQUIRE(!list.delCurrent("a"));
}

TEST_CASE("List: operations", "[list]") {
  List list;

  list.addHead("b");

  REQUIRE(list.addBefore("b", "a"));
  REQUIRE(list.addAfter("b", "c"));
  REQUIRE(!list.addBefore("missing", "x"));
  REQUIRE(!list.addAfter("missing", "x"));

  list.addTail("d");

  REQUIRE(list.delAfter("b"));
  REQUIRE(list.delBefore("d"));
  REQUIRE(list.toString() == "a d \n");
  REQUIRE(list.toReverseString() == "d a \n");
  REQUIRE(list.indexString(1) == "d\n");
  REQUIRE(list.indexString(-1) == "");
  REQUIRE(list.indexString(5) == "");

  list.printRegular();
  list.printReverse();
  list.printIndex(0);
}

TEST_CASE("List: copy", "[list]") {
  List list;

  list.addTail("a");
  list.addTail("d");

  List clone(list);

  REQUIRE(clone.delHead());
  REQUIRE(clone.delTail());
  REQUIRE(!clone.delTail());
  REQUIRE(clone.toString() == "\n");

  clone = list;

  REQUIRE(clone.delCurrent("d"));
  REQUIRE(!clone.delAfter("a"));
  REQUIRE(!clone.delBefore("a"));
  REQUIRE(clone.toString() == "a \n");
  REQUIRE(list.toReverseString() == "d a \n");
}

TEST_CASE("List: serialization", "[serialization]") {
  List list;

  list.addTail("alpha beta");
  list.addTail("строка\nnext");
  list.addTail("");

  string filename = "build/list.bin";

  REQUIRE(list.serialize(filename));

  List restored;
  restored.addTail("old");

  REQUIRE(restored.deserialize(filename));

  REQUIRE(restored.toString() == list.toString());
  REQUIRE(restored.toReverseString() == list.toReverseString());

  REQUIRE(!restored.deserialize("build/missing-list/file.bin"));
  REQUIRE(restored.toString() == list.toString());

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
  REQUIRE(restored.toString() == list.toString());

  ofstream damaged(filename, ios::binary);
  damaged << "invalid";
  damaged.close();

  REQUIRE(!restored.deserialize(filename));
  REQUIRE(restored.toString() == list.toString());

  List empty;

  REQUIRE(empty.serialize(filename));
  REQUIRE(restored.deserialize(filename));
  REQUIRE(restored.toString() == "\n");

  REQUIRE(list.serialize(filename));
}
