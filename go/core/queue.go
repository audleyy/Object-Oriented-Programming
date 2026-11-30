package core

import "fmt"

type queueNode struct {
  value string
  next  *queueNode
}

type Queue struct {
  head *queueNode
  tail *queueNode
}

func NewQueue() *Queue {
  return &Queue{}
}

func (queue *Queue) Clone() *Queue {
  result := NewQueue()

  for current := queue.head; current != nil; current = current.next {
    result.Enqueue(current.value)
  }

  return result
}

func (queue *Queue) Enqueue(value string) {
  newNode := &queueNode{value, nil}

  if queue.tail == nil {
    queue.head = newNode
  } else {
    queue.tail.next = newNode
  }

  queue.tail = newNode
}

func (queue *Queue) Dequeue() bool {
  if queue.head == nil {
    return false
  }

  queue.head = queue.head.next

  if queue.head == nil {
    queue.tail = nil
  }

  return true
}

func (queue *Queue) ToString() string {
  result := ""

  for current := queue.head; current != nil; current = current.next {
    result += current.value + " "
  }

  return result + "\n"
}

func (queue *Queue) Print() {
  fmt.Print(queue.ToString())
}
