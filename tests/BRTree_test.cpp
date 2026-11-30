#include "BRTree.h"
#include <catch2/catch_test_macros.hpp>
#include <string>

#include <fstream>

using namespace std;

TEST_CASE("RedBlackTree: operations", "[BRTree]") {
  RedBlackTree tree;

  REQUIRE(tree.valid());
  REQUIRE(!tree.remove(0));
  REQUIRE(!tree.contains(0));

  REQUIRE(tree.insert(20));
  REQUIRE(tree.insert(10));
  REQUIRE(tree.insert(30));
  REQUIRE(!tree.insert(20));
  REQUIRE(tree.toString() == "20(B) 10(R) 30(R) \n");

  tree.print();

  REQUIRE(tree.remove(20));
  REQUIRE(tree.remove(10));
  REQUIRE(tree.remove(30));
  REQUIRE(tree.valid());
}

TEST_CASE("RedBlackTree: random", "[BRTree]") {
  RedBlackTree tree;

  bool expected[501]{};
  int random = 42;

  for (int i = 0; i < 10000; ++i) {
    random = (random * 25173 + 13849) % 65536;
    int value = random % 501 - 250;

    random = (random * 25173 + 13849) % 65536;

    if (random / 256 % 2 == 0) {
      REQUIRE(tree.insert(value) == !expected[value + 250]);
      expected[value + 250] = true;
    } else {
      REQUIRE(tree.remove(value) == expected[value + 250]);
      expected[value + 250] = false;
    }

    REQUIRE(tree.valid());
    REQUIRE(tree.contains(value) == expected[value + 250]);
  }

  RedBlackTree clone(tree);

  REQUIRE(clone.valid());

  for (int i = -250; i <= 250; ++i) {
    REQUIRE(clone.contains(i) == expected[i + 250]);
  }

  REQUIRE(clone.insert(-1000));
  REQUIRE(!tree.contains(-1000));
  clone = tree;

  REQUIRE(!clone.contains(-1000));

  for (int i = -250; i <= 250; ++i) {
    if (expected[i + 250]) {
      REQUIRE(clone.remove(i));
      REQUIRE(clone.valid());
    }
  }

  REQUIRE(!clone.remove(0));
  REQUIRE(clone.valid());
  REQUIRE(clone.toString() == "\n");
}

TEST_CASE("RedBlackTree: serialization", "[serialization]") {
  RedBlackTree tree;

  tree.insert(20);
  tree.insert(10);
  tree.insert(30);
  tree.insert(-5);
  tree.insert(0);
  tree.insert(-2147483648);
  tree.insert(2147483647);

  string filename = "build/BRTree.bin";

  REQUIRE(tree.serialize(filename));

  RedBlackTree restored;
  restored.insert(99);

  REQUIRE(restored.deserialize(filename));

  REQUIRE(restored.valid());
  REQUIRE(restored.toString() == tree.toString());
  REQUIRE(restored.contains(-2147483648));

  REQUIRE(!restored.deserialize("build/missing-BRTree/file.bin"));
  REQUIRE(restored.toString() == tree.toString());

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
  REQUIRE(restored.toString() == tree.toString());

  ofstream damaged(filename, ios::binary);
  damaged << "invalid";
  damaged.close();

  REQUIRE(!restored.deserialize(filename));
  REQUIRE(restored.toString() == tree.toString());

  RedBlackTree empty;

  REQUIRE(empty.serialize(filename));
  REQUIRE(restored.deserialize(filename));
  REQUIRE(restored.valid());
  REQUIRE(!restored.contains(20));

  REQUIRE(tree.serialize(filename));
}
