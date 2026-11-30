#include "array.h"
#include "forwardList.h"
#include "list.h"
#include "stack.h"
#include "queue.h"
#include "BRTree.h"
#include "chaining.h"
#include "cuckoo.h"
#include "bloom.h"
#include <iostream>

using namespace std;

bool saveAndRestore(const ISerializable& original, ISerializable& restored, const string& filename) {
  if (!original.serialize(filename)) {
    cout << "Save error: " << filename << '\n';
    return false;
  }

  cout << "Saved: " << filename << '\n';

  if (!restored.deserialize(filename)) {
    cout << "Load error: " << filename << '\n';
    return false;
  }

  return true;
}

bool demoArray() {
  cout << "\nArray\n";

  Array original;
  Array restored;

  original.pushBack("apple");
  original.pushBack("banana");
  original.pushBack("orange");

  cout << "Before: ";
  original.print();

  if (!saveAndRestore(original, restored, "data/cpp/array.bin")) return false;

  cout << "After: ";
  restored.print();

  return original.toString() == restored.toString();
}

bool demoForwardList() {
  cout << "\nForwardList\n";

  ForwardList original;
  ForwardList restored;

  original.addToTail("apple");
  original.addToTail("banana");
  original.addToTail("orange");

  cout << "Before: ";
  original.printRegular();

  if (!saveAndRestore(original, restored, "data/cpp/forwardList.bin")) return false;

  cout << "After: ";
  restored.printRegular();

  return original.toString() == restored.toString();
}

bool demoList() {
  cout << "\nList\n";

  List original;
  List restored;

  original.addTail("apple");
  original.addTail("banana");
  original.addTail("orange");

  cout << "Before: ";
  original.printRegular();

  if (!saveAndRestore(original, restored, "data/cpp/list.bin")) return false;

  cout << "After: ";
  restored.printRegular();

  return original.toString() == restored.toString();
}

bool demoStack() {
  cout << "\nStack\n";

  Stack original;
  Stack restored;

  original.push("apple");
  original.push("banana");
  original.push("orange");

  cout << "Before: ";
  original.print();

  if (!saveAndRestore(original, restored, "data/cpp/stack.bin")) return false;

  cout << "After: ";
  restored.print();

  return original.toString() == restored.toString();
}

bool demoQueue() {
  cout << "\nQueue\n";

  Queue original;
  Queue restored;

  original.enqueue("apple");
  original.enqueue("banana");
  original.enqueue("orange");

  cout << "Before: ";
  original.print();

  if (!saveAndRestore(original, restored, "data/cpp/queue.bin")) return false;

  cout << "After: ";
  restored.print();

  return original.toString() == restored.toString();
}

bool demoRedBlackTree() {
  cout << "\nRedBlackTree\n";

  RedBlackTree original;
  RedBlackTree restored;

  original.insert(20);
  original.insert(10);
  original.insert(30);

  cout << "Before: ";
  original.print();

  if (!saveAndRestore(original, restored, "data/cpp/BRTree.bin")) return false;

  cout << "After: ";
  restored.print();

  return original.toString() == restored.toString();
}

bool demoChaining() {
  cout << "\nChaining\n";

  Chaining original;
  Chaining restored;

  if (!original.add("apple", "red")) return false;
  if (!original.add("banana", "yellow")) return false;
  if (!original.add("orange", "orange")) return false;

  cout << "Before: apple:red banana:yellow orange:orange\n";

  if (!saveAndRestore(original, restored, "data/cpp/chaining.bin")) return false;

  cout << "After: ";

  for (string key : {"apple", "banana", "orange"}) {
    if (!restored.contains(key) || restored.get(key) != original.get(key)) return false;

    cout << key << ':' << restored.get(key) << ' ';
  }

  cout << '\n';

  return true;
}

bool demoCuckoo() {
  cout << "\nCuckoo\n";

  Cuckoo original;
  Cuckoo restored;

  if (!original.add("apple", "red")) return false;
  if (!original.add("banana", "yellow")) return false;
  if (!original.add("orange", "orange")) return false;

  cout << "Before: apple:red banana:yellow orange:orange\n";

  if (!saveAndRestore(original, restored, "data/cpp/cuckoo.bin")) return false;

  cout << "After: ";

  for (string key : {"apple", "banana", "orange"}) {
    if (!restored.contains(key) || restored.get(key) != original.get(key)) return false;

    cout << key << ':' << restored.get(key) << ' ';
  }

  cout << '\n';

  return true;
}

bool demoBloomFilter() {
  cout << "\nBloomFilter\n";

  BloomFilter original(128);
  BloomFilter restored(128);

  original.add("apple");
  original.add("banana");
  original.add("orange");

  cout << "Before: apple banana orange\n";

  if (!saveAndRestore(original, restored, "data/cpp/bloom.bin")) return false;

  cout << "After: ";

  for (string key : {"apple", "banana", "orange"}) {
    if (!restored.mightContain(key)) return false;

    cout << key << ' ';
  }

  cout << '\n';

  return true;
}

int main() {
  cout << "C++: binary serialization\n";

  if (!demoArray()) return 1;
  if (!demoForwardList()) return 1;
  if (!demoList()) return 1;
  if (!demoStack()) return 1;
  if (!demoQueue()) return 1;
  if (!demoRedBlackTree()) return 1;
  if (!demoChaining()) return 1;
  if (!demoCuckoo()) return 1;
  if (!demoBloomFilter()) return 1;

  cout << "\nAll structures restored.\n";

  return 0;
}
