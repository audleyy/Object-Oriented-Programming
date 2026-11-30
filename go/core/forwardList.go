package core

import "fmt"

type forwardNode struct {
  value string
  next  *forwardNode
}

type ForwardList struct {
  head *forwardNode
}

func NewForwardList() *ForwardList {
  return &ForwardList{}
}

func (list *ForwardList) Clone() *ForwardList {
  result := NewForwardList()
  var last *forwardNode

  for current := list.head; current != nil; current = current.next {
    node := &forwardNode{current.value, nil}

    if last == nil {
      result.head = node
    } else {
      last.next = node
    }

    last = node
  }

  return result
}

func (list *ForwardList) findNode(value string) *forwardNode {
  for current := list.head; current != nil; current = current.next {
    if current.value == value {
      return current
    }
  }

  return nil
}

func (list *ForwardList) findPrevious(node *forwardNode) *forwardNode {
  for current := list.head; current != nil; current = current.next {
    if current.next == node {
      return current
    }
  }

  return nil
}

func (list *ForwardList) AddToHead(value string) {
  list.head = &forwardNode{value, list.head}
}

func (list *ForwardList) AddToTail(value string) {
  last := list.findPrevious(nil)

  if last == nil {
    list.AddToHead(value)
  } else {
    last.next = &forwardNode{value, nil}
  }
}

func (list *ForwardList) AddBefore(target string, value string) bool {
  node := list.findNode(target)

  if node == nil {
    return false
  }

  if node == list.head {
    list.AddToHead(value)
  } else {
    previous := list.findPrevious(node)

    previous.next = &forwardNode{value, node}
  }

  return true
}

func (list *ForwardList) AddAfter(target string, value string) bool {
  node := list.findNode(target)

  if node == nil {
    return false
  }

  node.next = &forwardNode{value, node.next}

  return true
}

func (list *ForwardList) DeleteHead() bool {
  if list.head == nil {
    return false
  }

  list.head = list.head.next

  return true
}

func (list *ForwardList) DeleteTail() bool {
  last := list.findPrevious(nil)

  if last == list.head {
    return list.DeleteHead()
  }

  list.findPrevious(last).next = nil

  return true
}

func (list *ForwardList) DeleteBefore(target string) bool {
  node := list.findNode(target)

  if node == nil || node == list.head {
    return false
  }

  toDelete := list.findPrevious(node)

  if toDelete == list.head {
    return list.DeleteHead()
  }

  list.findPrevious(toDelete).next = node

  return true
}

func (list *ForwardList) DeleteAfter(target string) bool {
  node := list.findNode(target)

  if node == nil || node.next == nil {
    return false
  }

  toDelete := node.next

  node.next = toDelete.next

  return true
}

func (list *ForwardList) DeleteCurrent(target string) bool {
  node := list.findNode(target)

  if node == nil {
    return false
  }

  if node == list.head {
    return list.DeleteHead()
  }

  list.findPrevious(node).next = node.next

  return true
}

func (list *ForwardList) ToString() string {
  result := ""

  for current := list.head; current != nil; current = current.next {
    result += current.value + " "
  }

  return result + "\n"
}

func (list *ForwardList) PrintRegular() {
  fmt.Print(list.ToString())
}

func (list *ForwardList) ToReverseString() string {
  result := ""

  list.appendReverse(list.head, &result)

  return result + "\n"
}

func (list *ForwardList) PrintReverse() {
  fmt.Print(list.ToReverseString())
}

func (list *ForwardList) appendReverse(node *forwardNode, result *string) {
  if node == nil {
    return
  }

  list.appendReverse(node.next, result)
  *result += node.value + " "
}

func (list *ForwardList) IndexString(index int) string {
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

func (list *ForwardList) PrintIndex(index int) {
  fmt.Print(list.IndexString(index))
}
