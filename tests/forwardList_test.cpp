#include "forwardList.h"
#include <catch2/catch_test_macros.hpp>
#include <string>

#include <fstream>

using namespace std;

TEST_CASE("ForwardList: empty", "[forwardList]") {
  ForwardList list;

  REQUIRE(!list.deleteHead());
  REQUIRE(!list.deleteTail());
  REQUIRE(!list.deleteCurrent("a"));
}

TEST_CASE("ForwardList: operations", "[forwardList]") {
  ForwardList list;

  list.addToTail("b");
  list.addToTail("temporary");

  REQUIRE(list.deleteTail());
  REQUIRE(list.addBefore("b", "a"));
  REQUIRE(list.addAfter("b", "c"));
  REQUIRE(!list.addBefore("missing", "x"));
  REQUIRE(!list.addAfter("missing", "x"));

  REQUIRE(list.toString() == "a b c \n");
  REQUIRE(list.toReverseString() == "c b a \n");
  REQUIRE(list.indexString(1) == "b\n");
  REQUIRE(list.indexString(-1) == "");
  REQUIRE(list.indexString(3) == "");

  REQUIRE(list.addBefore("c", "x"));
  REQUIRE(list.deleteCurrent("x"));

  list.printRegular();
  list.printReverse();
  list.printIndex(0);
}

TEST_CASE("ForwardList: copy", "[forwardList]") {
  ForwardList list;

  list.addToTail("a");
  list.addToTail("b");
  list.addToTail("c");

  ForwardList clone(list);

  REQUIRE(clone.deleteBefore("b"));
  REQUIRE(clone.deleteAfter("b"));
  REQUIRE(!clone.deleteBefore("b"));
  REQUIRE(!clone.deleteAfter("b"));
  REQUIRE(clone.deleteTail());
  REQUIRE(!clone.deleteTail());

  clone = list;

  REQUIRE(clone.deleteBefore("c"));
  REQUIRE(clone.toString() == "a c \n");

  clone = list;

  REQUIRE(clone.deleteCurrent("b"));
  REQUIRE(clone.deleteTail());
  REQUIRE(clone.toString() == "a \n");
  REQUIRE(clone.deleteCurrent("a"));
  REQUIRE(list.toString() == "a b c \n");
}

TEST_CASE("ForwardList: serialization", "[serialization]") {
  ForwardList list;

  list.addToTail("alpha beta");
  list.addToTail("строка\nnext");
  list.addToTail("");

  string filename = "build/forwardList.bin";

  REQUIRE(list.serialize(filename));

  ForwardList restored;
  restored.addToTail("old");

  REQUIRE(restored.deserialize(filename));

  REQUIRE(restored.toString() == list.toString());

  REQUIRE(!restored.deserialize("build/missing-forwardList/file.bin"));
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

  ForwardList empty;

  REQUIRE(empty.serialize(filename));
  REQUIRE(restored.deserialize(filename));
  REQUIRE(restored.toString() == "\n");

  REQUIRE(list.serialize(filename));
}
