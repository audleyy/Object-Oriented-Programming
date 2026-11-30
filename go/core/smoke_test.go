package core

import (
  "fmt"
  "math/rand"
  "testing"
)

func check(t *testing.T, condition bool) {
  t.Helper()
  if !condition {
    t.Fatal("unexpected result")
  }
}

func TestArray(t *testing.T) {
  array := NewArray()
  array.PushIndex(0, "x")
  check(t, array.Length() == 0)
  array.PushBack("a")
  array.PushBack("c")
  array.PushIndex(1, "b")
  array.PushIndex(3, "ignored")
  check(t, array.Length() == 3 && array.Get(1) == "b")
  check(t, array.Get(-1) == "" && array.Get(3) == "")
  clone := array.Clone()
  clone.Replace(0, "z")
  clone.Replace(-1, "ignored")
  clone.Remove(1)
  check(t, array.Get(0) == "a" && array.Length() == 3)
  check(t, clone.Get(0) == "z" && clone.Get(1) == "c")
  clone.Remove(0)
  clone.Remove(0)
  clone.Remove(0)
  check(t, clone.Length() == 0)
  array.Print()
}

func TestForwardList(t *testing.T) {
  list := NewForwardList()
  check(t, !list.DeleteHead() && !list.DeleteTail() && !list.DeleteCurrent("a"))
  list.AddToTail("b")
  check(t, list.AddBefore("b", "a") && list.AddAfter("b", "c"))
  check(t, list.AddBefore("c", "x") && list.DeleteCurrent("x"))
  check(t, !list.AddBefore("missing", "x") && !list.AddAfter("missing", "x"))
  clone := list.Clone()
  check(t, clone.DeleteBefore("b") && clone.DeleteAfter("b"))
  check(t, !clone.DeleteBefore("b") && !clone.DeleteAfter("b"))
  check(t, clone.DeleteTail() && !clone.DeleteTail())
  clone = list.Clone()
  check(t, clone.DeleteBefore("c") && clone.DeleteTail())
  check(t, clone.head.value == "a" && clone.head.next == nil)
  check(t, clone.DeleteCurrent("a"))
  check(t, list.head.next.value == "b")
  list.PrintIndex(-1)
  list.PrintIndex(3)
  list.PrintIndex(1)
  list.PrintRegular()
  list.PrintReverse()
}

func TestList(t *testing.T) {
  list := NewList()
  check(t, !list.DelHead() && !list.DelTail() && !list.DelCurrent("a"))
  list.AddHead("b")
  check(t, list.AddBefore("b", "a") && list.AddAfter("b", "c"))
  check(t, !list.AddBefore("missing", "x") && !list.AddAfter("missing", "x"))
  list.AddTail("d")
  check(t, list.DelAfter("b") && list.DelBefore("d"))
  check(t, list.head.value == "a" && list.tail.value == "d")
  check(t, list.head.next == list.tail && list.tail.prev == list.head)
  clone := list.Clone()
  check(t, clone.DelHead() && clone.DelTail() && !clone.DelTail())
  check(t, clone.head == nil && clone.tail == nil)
  clone = list.Clone()
  check(t, clone.DelCurrent("d") && !clone.DelAfter("a") && !clone.DelBefore("a"))
  check(t, list.tail.value == "d")
  list.PrintRegular()
  list.PrintReverse()
  list.PrintIndex(-1)
  list.PrintIndex(5)
  list.PrintIndex(1)
}

func TestStackAndQueue(t *testing.T) {
  stack := NewStack()
  check(t, !stack.Pop() && stack.IsEmpty())
  stack.Push("a")
  stack.Push("b")
  clone := stack.Clone()
  check(t, clone.Pop() && clone.head.value == "a" && stack.head.value == "b")
  check(t, stack.Pop() && stack.Pop() && stack.IsEmpty())
  clone.Print()
  queue := NewQueue()
  check(t, !queue.Dequeue())
  queue.Enqueue("a")
  queue.Enqueue("b")
  copied := queue.Clone()
  check(t, copied.Dequeue() && copied.head.value == "b" && queue.head.value == "a")
  check(t, queue.Dequeue() && queue.Dequeue() && !queue.Dequeue())
  check(t, queue.head == nil && queue.tail == nil)
  queue.Enqueue("c")
  check(t, queue.head == queue.tail && queue.head.value == "c")
  queue.Print()
}

func TestRedBlackTree(t *testing.T) {
  tree := NewRedBlackTree()
  expected := make(map[int]bool)
  random := rand.New(rand.NewSource(42))
  for i := 0; i < 10000; i++ {
    value := random.Intn(501) - 250
    if random.Intn(2) == 0 {
      check(t, tree.Insert(value) == !expected[value])
      expected[value] = true
    } else {
      check(t, tree.Remove(value) == expected[value])
      delete(expected, value)
    }
    check(t, tree.Valid() && tree.Contains(value) == expected[value])
  }

  clone := tree.Clone()
  check(t, clone.Valid())
  for i := -250; i <= 250; i++ {
    check(t, clone.Contains(i) == expected[i])
  }
  check(t, clone.Insert(-1000) && !tree.Contains(-1000))
  for value := range expected {
    check(t, clone.Remove(value) && clone.Valid())
  }
  check(t, clone.Remove(-1000) && clone.Valid() && !clone.Remove(0))
  tree.Print()
}

func testHashTable(t *testing.T, table HashTable) {
  t.Helper()
  check(t, !table.Contains("missing") && !table.Remove("missing"))
  for i := 0; i < 500; i++ {
    check(t, table.Add(fmt.Sprintf("key%d", i)))
  }

  for i := 0; i < 500; i++ {
    key := fmt.Sprintf("key%d", i)
    check(t, table.Contains(key) && !table.Add(key))
    if i%2 == 0 {
      check(t, table.Remove(key) && !table.Contains(key))
    }
  }

  for i := 0; i < 500; i++ {
    check(t, table.Contains(fmt.Sprintf("key%d", i)) == (i%2 != 0))
  }
}

func TestHashTables(t *testing.T) {
  var chaining Chaining
  var cuckoo Cuckoo
  check(t, chaining.Clone().Add("a") && cuckoo.Clone().Add("a"))
  testHashTable(t, &chaining)
  testHashTable(t, &cuckoo)
  check(t, chaining.Clone().Remove("key1") && chaining.Contains("key1"))
  check(t, cuckoo.Clone().Remove("key1") && cuckoo.Contains("key1"))
  collision := NewCuckoo()
  check(t, collision.Add("") && collision.Add("\x00"))
  check(t, !collision.Add("\x00\x00"))
  check(t, collision.Contains("") && collision.Contains("\x00") && !collision.Contains("\x00\x00"))
  empty := NewBloomFilter(0)
  empty.Add("a")
  check(t, !empty.MightContain("a"))
  bloom := NewBloomFilter(128)
  bloom.Add("a")
  copy := bloom.Clone()
  check(t, copy.MightContain("a"))
  copy.Add("other")
  check(t, !bloom.MightContain("other"))
}
