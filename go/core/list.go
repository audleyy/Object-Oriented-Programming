package core

import "fmt"

type listNode struct {
  value string
  next  *listNode
  prev  *listNode
}

type List struct {
  head *listNode
  tail *listNode
}

func NewList() *List {
  return &List{}
}

func (list *List) Clone() *List {
  result := NewList()

  for current := list.head; current != nil; current = current.next {
    result.AddTail(current.value)
  }

  return result
}

func (list *List) findNode(value string) *listNode {
  for current := list.head; current != nil; current = current.next {
    if current.value == value {
      return current
    }
  }

  return nil
}

func (list *List) insertBetween(previous *listNode, next *listNode, value string) {
  node := &listNode{value, next, previous}

  if previous != nil {
    previous.next = node
  } else {
    list.head = node
  }

  if next != nil {
    next.prev = node
  } else {
    list.tail = node
  }
}

func (list *List) deleteNode(node *listNode) {
  if node.prev != nil {
    node.prev.next = node.next
  } else {
    list.head = node.next
  }

  if node.next != nil {
    node.next.prev = node.prev
  } else {
    list.tail = node.prev
  }
}

func (list *List) AddHead(value string) {
  list.insertBetween(nil, list.head, value)
}

func (list *List) AddTail(value string) {
  list.insertBetween(list.tail, nil, value)
}

func (list *List) AddBefore(target string, value string) bool {
  node := list.findNode(target)

  if node == nil {
    return false
  }

  list.insertBetween(node.prev, node, value)

  return true
}

func (list *List) AddAfter(target string, value string) bool {
  node := list.findNode(target)

  if node == nil {
    return false
  }

  list.insertBetween(node, node.next, value)

  return true
}

func (list *List) DelHead() bool {
  if list.head == nil {
    return false
  }

  list.deleteNode(list.head)

  return true
}

func (list *List) DelTail() bool {
  if list.tail == nil {
    return false
  }

  list.deleteNode(list.tail)

  return true
}

func (list *List) DelBefore(target string) bool {
  node := list.findNode(target)

  if node == nil || node.prev == nil {
    return false
  }

  list.deleteNode(node.prev)

  return true
}

func (list *List) DelAfter(target string) bool {
  node := list.findNode(target)

  if node == nil || node.next == nil {
    return false
  }

  list.deleteNode(node.next)

  return true
}

func (list *List) DelCurrent(target string) bool {
  node := list.findNode(target)

  if node == nil {
    return false
  }

  list.deleteNode(node)

  return true
}

func (list *List) ToString() string {
  result := ""

  for current := list.head; current != nil; current = current.next {
    result += current.value + " "
  }

  return result + "\n"
}

func (list *List) PrintRegular() {
  fmt.Print(list.ToString())
}

func (list *List) ToReverseString() string {
  result := ""

  for current := list.tail; current != nil; current = current.prev {
    result += current.value + " "
  }

  return result + "\n"
}

func (list *List) PrintReverse() {
  fmt.Print(list.ToReverseString())
}

func (list *List) IndexString(index int) string {
  if index < 0 {
    return ""
  }

  current := list.head

  for i := 0; i < index && current != nil; i++ {
    current = current.next
  }

  if current == nil {
    return ""
  }

  return current.value + "\n"
}

func (list *List) PrintIndex(index int) {
  fmt.Print(list.IndexString(index))
}
