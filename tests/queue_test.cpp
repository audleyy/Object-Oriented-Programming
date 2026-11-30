#include "queue.h"
#include <catch2/catch_test_macros.hpp>
#include <string>

#include <fstream>

using namespace std;

TEST_CASE("Queue: empty", "[queue]") {
  Queue queue;

  REQUIRE(!queue.dequeue());
}

TEST_CASE("Queue: operations", "[queue]") {
  Queue queue;

  queue.enqueue("a");
  queue.enqueue("b");

  REQUIRE(queue.toString() == "a b \n");

  REQUIRE(queue.dequeue());
  REQUIRE(queue.toString() == "b \n");

  queue.print();
}

TEST_CASE("Queue: copy", "[queue]") {
  Queue queue;

  queue.enqueue("a");
  queue.enqueue("b");

  Queue clone(queue);

  REQUIRE(clone.dequeue());
  REQUIRE(clone.toString() == "b \n");
  REQUIRE(queue.toString() == "a b \n");

  clone = queue;

  REQUIRE(clone.toString() == "a b \n");

  REQUIRE(queue.dequeue());
  REQUIRE(queue.dequeue());
  REQUIRE(!queue.dequeue());

  queue.enqueue("c");

  REQUIRE(queue.toString() == "c \n");
}

TEST_CASE("Queue: serialization", "[serialization]") {
  Queue queue;

  queue.enqueue("alpha beta");
  queue.enqueue("строка\nnext");
  queue.enqueue("");

  string filename = "build/queue.bin";

  REQUIRE(queue.serialize(filename));

  Queue restored;
  restored.enqueue("old");

  REQUIRE(restored.deserialize(filename));

  REQUIRE(restored.toString() == queue.toString());

  REQUIRE(!restored.deserialize("build/missing-queue/file.bin"));
  REQUIRE(restored.toString() == queue.toString());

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
  REQUIRE(restored.toString() == queue.toString());

  ofstream damaged(filename, ios::binary);
  damaged << "invalid";
  damaged.close();

  REQUIRE(!restored.deserialize(filename));
  REQUIRE(restored.toString() == queue.toString());

  Queue empty;

  REQUIRE(empty.serialize(filename));
  REQUIRE(restored.deserialize(filename));
  REQUIRE(restored.toString() == "\n");

  REQUIRE(queue.serialize(filename));
}
