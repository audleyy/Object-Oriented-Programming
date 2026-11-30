package benchmarks

import (
  "strconv"
  "testing"

  "lab3/core"
)

func BenchmarkRedBlackTree(b *testing.B) {
  tree := core.NewRedBlackTree()

  for i := 0; i < 100; i++ {
    tree.Insert(i)
  }

  b.ResetTimer()

  for i := 0; i < b.N; i++ {
    tree.Insert(100)
    tree.Remove(100)
  }
}

func BenchmarkArray(b *testing.B) {
  array := core.NewArray()

  for i := 0; i < 100; i++ {
    array.PushBack("a")
  }

  b.ResetTimer()

  for i := 0; i < b.N; i++ {
    array.PushBack("a")
    array.Remove(100)
    array.Length()
  }
}

func BenchmarkBloomFilter(b *testing.B) {
  filter := core.NewBloomFilter(4096)

  for i := 0; i < 100; i++ {
    filter.Add("key" + strconv.Itoa(i))
  }

  var found bool
  b.ResetTimer()

  for i := 0; i < b.N; i++ {
    found = filter.MightContain("key50")
  }

  b.StopTimer()

  if !found {
    b.Fatal("key not found")
  }
}

func BenchmarkChaining(b *testing.B) {
  table := core.NewChaining()

  for i := 0; i < 100; i++ {
    if !table.Add("key" + strconv.Itoa(i), "value" + strconv.Itoa(i)) {
      b.Fatal("cannot add key")
    }
  }

  var value string
  b.ResetTimer()

  for i := 0; i < b.N; i++ {
    value = table.Get("key50")
  }

  b.StopTimer()

  if value != "value50" {
    b.Fatal("wrong value")
  }
}

func BenchmarkCuckoo(b *testing.B) {
  table := core.NewCuckoo()

  for i := 0; i < 100; i++ {
    if !table.Add("key" + strconv.Itoa(i), "value" + strconv.Itoa(i)) {
      b.Fatal("cannot add key")
    }
  }

  var value string
  b.ResetTimer()

  for i := 0; i < b.N; i++ {
    value = table.Get("key50")
  }

  b.StopTimer()

  if value != "value50" {
    b.Fatal("wrong value")
  }
}

func BenchmarkForwardList(b *testing.B) {
  list := core.NewForwardList()

  for i := 0; i < 100; i++ {
    list.AddToHead("a")
  }

  b.ResetTimer()

  for i := 0; i < b.N; i++ {
    list.AddToHead("a")
    list.DeleteHead()
  }
}

func BenchmarkList(b *testing.B) {
  list := core.NewList()

  for i := 0; i < 100; i++ {
    list.AddHead("a")
  }

  b.ResetTimer()

  for i := 0; i < b.N; i++ {
    list.AddHead("a")
    list.DelHead()
  }
}

func BenchmarkQueue(b *testing.B) {
  queue := core.NewQueue()

  for i := 0; i < 100; i++ {
    queue.Enqueue("a")
  }

  b.ResetTimer()

  for i := 0; i < b.N; i++ {
    queue.Enqueue("a")
    queue.Dequeue()
  }
}

func BenchmarkStack(b *testing.B) {
  stack := core.NewStack()

  for i := 0; i < 100; i++ {
    stack.Push("a")
  }

  b.ResetTimer()

  for i := 0; i < b.N; i++ {
    stack.Push("a")
    stack.Pop()
  }
}
