package core

import "fmt"

type stackNode struct {
  value string
  next  *stackNode
}

type Stack struct {
  head *stackNode
}

func NewStack() *Stack {
  return &Stack{}
}

func (stack *Stack) Clone() *Stack {
  result := NewStack()
  var last *stackNode
  for current := stack.head; current != nil; current = current.next {
    node := &stackNode{current.value, nil}
    if last == nil {
      result.head = node
    } else {
      last.next = node
    }

    last = node
  }
  return result
}

func (stack *Stack) IsEmpty() bool {
  return stack.head == nil
}

func (stack *Stack) Push(value string) {
  stack.head = &stackNode{value, stack.head}
}

func (stack *Stack) Pop() bool {
  if stack.IsEmpty() {
    return false
  }

  stack.head = stack.head.next
  return true
}

func (stack *Stack) Print() {
  for current := stack.head; current != nil; current = current.next {
    fmt.Printf("%s ", current.value)
  }

  fmt.Println()
}
