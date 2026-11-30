#include "stack.h"
#include <catch2/catch_test_macros.hpp>
#include <string>

#include <fstream>

using namespace std;

TEST_CASE("Stack: empty", "[stack]") {
  Stack stack;

  REQUIRE(!stack.pop());
  REQUIRE(stack.isEmpty());
}

TEST_CASE("Stack: operations", "[stack]") {
  Stack stack;

  stack.push("a");
  stack.push("b");

  REQUIRE(stack.toString() == "b a \n");

  REQUIRE(stack.pop());
  REQUIRE(stack.toString() == "a \n");

  stack.print();
}

TEST_CASE("Stack: copy", "[stack]") {
  Stack stack;

  stack.push("a");
  stack.push("b");

  Stack clone(stack);

  REQUIRE(clone.pop());
  REQUIRE(clone.toString() == "a \n");
  REQUIRE(stack.toString() == "b a \n");

  clone = stack;

  REQUIRE(clone.toString() == "b a \n");

  REQUIRE(stack.pop());
  REQUIRE(stack.pop());
  REQUIRE(stack.isEmpty());
  REQUIRE(!stack.pop());
}

TEST_CASE("Stack: serialization", "[serialization]") {
  Stack stack;

  stack.push("alpha beta");
  stack.push("строка\nnext");
  stack.push("");

  string filename = "build/stack.bin";

  REQUIRE(stack.serialize(filename));

  Stack restored;
  restored.push("old");

  REQUIRE(restored.deserialize(filename));

  REQUIRE(restored.toString() == stack.toString());
  REQUIRE(restored.pop());
  REQUIRE(restored.toString() == "строка\nnext alpha beta \n");
  REQUIRE(restored.deserialize(filename));

  REQUIRE(!restored.deserialize("build/missing-stack/file.bin"));
  REQUIRE(restored.toString() == stack.toString());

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
  REQUIRE(restored.toString() == stack.toString());

  ofstream damaged(filename, ios::binary);
  damaged << "invalid";
  damaged.close();

  REQUIRE(!restored.deserialize(filename));
  REQUIRE(restored.toString() == stack.toString());

  Stack empty;

  REQUIRE(empty.serialize(filename));
  REQUIRE(restored.deserialize(filename));
  REQUIRE(restored.toString() == "\n");

  REQUIRE(stack.serialize(filename));
}
