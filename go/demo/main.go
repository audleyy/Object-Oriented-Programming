package main

import (
  "fmt"
  "os"

  "lab3/core"
)

func saveAndRestore(original core.Serializable, restored core.Serializable, filename string) bool {
  if !original.Serialize(filename) {
    fmt.Println("Save error:", filename)
    return false
  }

  fmt.Println("Saved:", filename)

  if !restored.Deserialize(filename) {
    fmt.Println("Load error:", filename)
    return false
  }

  return true
}

func demoArray() bool {
  fmt.Println("\nArray")

  original := core.NewArray()
  restored := core.NewArray()

  original.PushBack("apple")
  original.PushBack("banana")
  original.PushBack("orange")

  fmt.Print("Before: ")
  original.Print()

  if !saveAndRestore(original, restored, "../data/go/array.json") {
    return false
  }

  fmt.Print("After: ")
  restored.Print()

  return original.ToString() == restored.ToString()
}

func demoForwardList() bool {
  fmt.Println("\nForwardList")

  original := core.NewForwardList()
  restored := core.NewForwardList()

  original.AddToTail("apple")
  original.AddToTail("banana")
  original.AddToTail("orange")

  fmt.Print("Before: ")
  original.PrintRegular()

  if !saveAndRestore(original, restored, "../data/go/forwardList.json") {
    return false
  }

  fmt.Print("After: ")
  restored.PrintRegular()

  return original.ToString() == restored.ToString()
}

func demoList() bool {
  fmt.Println("\nList")

  original := core.NewList()
  restored := core.NewList()

  original.AddTail("apple")
  original.AddTail("banana")
  original.AddTail("orange")

  fmt.Print("Before: ")
  original.PrintRegular()

  if !saveAndRestore(original, restored, "../data/go/list.json") {
    return false
  }

  fmt.Print("After: ")
  restored.PrintRegular()

  return original.ToString() == restored.ToString()
}

func demoStack() bool {
  fmt.Println("\nStack")

  original := core.NewStack()
  restored := core.NewStack()

  original.Push("apple")
  original.Push("banana")
  original.Push("orange")

  fmt.Print("Before: ")
  original.Print()

  if !saveAndRestore(original, restored, "../data/go/stack.json") {
    return false
  }

  fmt.Print("After: ")
  restored.Print()

  return original.ToString() == restored.ToString()
}

func demoQueue() bool {
  fmt.Println("\nQueue")

  original := core.NewQueue()
  restored := core.NewQueue()

  original.Enqueue("apple")
  original.Enqueue("banana")
  original.Enqueue("orange")

  fmt.Print("Before: ")
  original.Print()

  if !saveAndRestore(original, restored, "../data/go/queue.json") {
    return false
  }

  fmt.Print("After: ")
  restored.Print()

  return original.ToString() == restored.ToString()
}

func demoRedBlackTree() bool {
  fmt.Println("\nRedBlackTree")

  original := core.NewRedBlackTree()
  restored := core.NewRedBlackTree()

  original.Insert(20)
  original.Insert(10)
  original.Insert(30)

  fmt.Print("Before: ")
  original.Print()

  if !saveAndRestore(original, restored, "../data/go/BRTree.json") {
    return false
  }

  fmt.Print("After: ")
  restored.Print()

  return original.ToString() == restored.ToString()
}

func demoChaining() bool {
  fmt.Println("\nChaining")

  original := core.NewChaining()
  restored := core.NewChaining()

  if !original.Add("apple", "red") {
    return false
  }
  if !original.Add("banana", "yellow") {
    return false
  }
  if !original.Add("orange", "orange") {
    return false
  }

  fmt.Println("Before: apple:red banana:yellow orange:orange")

  if !saveAndRestore(original, restored, "../data/go/chaining.json") {
    return false
  }

  fmt.Print("After: ")

  for _, key := range []string{"apple", "banana", "orange"} {
    if !restored.Contains(key) || restored.Get(key) != original.Get(key) {
      return false
    }

    fmt.Print(key, ":", restored.Get(key), " ")
  }

  fmt.Println()

  return true
}

func demoCuckoo() bool {
  fmt.Println("\nCuckoo")

  original := core.NewCuckoo()
  restored := core.NewCuckoo()

  if !original.Add("apple", "red") {
    return false
  }
  if !original.Add("banana", "yellow") {
    return false
  }
  if !original.Add("orange", "orange") {
    return false
  }

  fmt.Println("Before: apple:red banana:yellow orange:orange")

  if !saveAndRestore(original, restored, "../data/go/cuckoo.json") {
    return false
  }

  fmt.Print("After: ")

  for _, key := range []string{"apple", "banana", "orange"} {
    if !restored.Contains(key) || restored.Get(key) != original.Get(key) {
      return false
    }

    fmt.Print(key, ":", restored.Get(key), " ")
  }

  fmt.Println()

  return true
}

func demoBloomFilter() bool {
  fmt.Println("\nBloomFilter")

  original := core.NewBloomFilter(128)
  restored := core.NewBloomFilter(128)

  original.Add("apple")
  original.Add("banana")
  original.Add("orange")

  fmt.Println("Before: apple banana orange")

  if !saveAndRestore(original, restored, "../data/go/bloom.json") {
    return false
  }

  fmt.Print("After: ")

  for _, key := range []string{"apple", "banana", "orange"} {
    if !restored.MightContain(key) {
      return false
    }

    fmt.Print(key, " ")
  }

  fmt.Println()

  return true
}

func main() {
  fmt.Println("Go: JSON serialization")

  if !demoArray() {
    os.Exit(1)
  }

  if !demoForwardList() {
    os.Exit(1)
  }

  if !demoList() {
    os.Exit(1)
  }

  if !demoStack() {
    os.Exit(1)
  }

  if !demoQueue() {
    os.Exit(1)
  }

  if !demoRedBlackTree() {
    os.Exit(1)
  }

  if !demoChaining() {
    os.Exit(1)
  }

  if !demoCuckoo() {
    os.Exit(1)
  }

  if !demoBloomFilter() {
    os.Exit(1)
  }

  fmt.Println("\nAll structures restored.")
}
