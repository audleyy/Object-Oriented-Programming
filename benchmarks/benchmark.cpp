#include "BRTree.h"
#include "array.h"
#include "bloom.h"
#include "chaining.h"
#include "cuckoo.h"
#include "forwardList.h"
#include "list.h"
#include "queue.h"
#include "stack.h"
#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <string>

using namespace std;

TEST_CASE("RedBlackTree benchmark", "[benchmark]") {
  RedBlackTree tree;

  for (int i = 0; i < 100; ++i) {
    tree.insert(i);
  }

  BENCHMARK("RedBlackTree") {
    tree.insert(100);

    return tree.remove(100);
  };
}

TEST_CASE("Array benchmark", "[benchmark]") {
  Array array;

  for (int i = 0; i < 100; ++i) {
    array.pushBack("a");
  }

  BENCHMARK("Array") {
    array.pushBack("a");
    array.remove(100);

    return array.length();
  };
}

TEST_CASE("BloomFilter benchmark", "[benchmark]") {
  BloomFilter filter(4096);

  for (int i = 0; i < 100; ++i) {
    filter.add("key" + to_string(i));
  }

  BENCHMARK("BloomFilter") {
    return filter.mightContain("key50");
  };
}

TEST_CASE("Chaining benchmark", "[benchmark]") {
  Chaining table;

  for (int i = 0; i < 100; ++i) {
    REQUIRE(table.add("key" + to_string(i), "value" + to_string(i)));
  }

  BENCHMARK("Chaining") {
    return table.get("key50");
  };
}

TEST_CASE("Cuckoo benchmark", "[benchmark]") {
  Cuckoo table;

  for (int i = 0; i < 100; ++i) {
    REQUIRE(table.add("key" + to_string(i), "value" + to_string(i)));
  }

  BENCHMARK("Cuckoo") {
    return table.get("key50");
  };
}

TEST_CASE("ForwardList benchmark", "[benchmark]") {
  ForwardList list;

  for (int i = 0; i < 100; ++i) {
    list.addToHead("a");
  }

  BENCHMARK("ForwardList") {
    list.addToHead("a");

    return list.deleteHead();
  };
}

TEST_CASE("List benchmark", "[benchmark]") {
  List list;

  for (int i = 0; i < 100; ++i) {
    list.addHead("a");
  }

  BENCHMARK("List") {
    list.addHead("a");

    return list.delHead();
  };
}

TEST_CASE("Queue benchmark", "[benchmark]") {
  Queue queue;

  for (int i = 0; i < 100; ++i) {
    queue.enqueue("a");
  }

  BENCHMARK("Queue") {
    queue.enqueue("a");

    return queue.dequeue();
  };
}

TEST_CASE("Stack benchmark", "[benchmark]") {
  Stack stack;

  for (int i = 0; i < 100; ++i) {
    stack.push("a");
  }

  BENCHMARK("Stack") {
    stack.push("a");

    return stack.pop();
  };
}
