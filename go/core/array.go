package core

import (
  "fmt"
  "math"
)

type Array struct {
  data []string
  size int
}

func NewArray() *Array {
  return &Array{}
}

func (arr *Array) Clone() *Array {
  result := NewArray()
  result.size = arr.size
  result.data = make([]string, arr.size)

  for i := 0; i < arr.size; i++ {
    result.data[i] = arr.data[i]
  }
  return result
}

func (arr *Array) isValidIndex(index int) bool {
  return index >= 0 && index < arr.size
}

func (arr *Array) insertAt(index int, value string) {
  if arr.size == math.MaxInt {
    panic("Array is too large")
  }

  newData := make([]string, arr.size+1)

  for i := 0; i < index; i++ {
    newData[i] = arr.data[i]
  }

  newData[index] = value

  for i := index; i < arr.size; i++ {
    newData[i+1] = arr.data[i]
  }

  arr.data = newData
  arr.size++
}

func (arr *Array) PushIndex(index int, value string) {
  if arr.isValidIndex(index) {
    arr.insertAt(index, value)
  }
}

func (arr *Array) PushBack(value string) {
  arr.insertAt(arr.size, value)
}

func (arr *Array) Get(index int) string {
  if !arr.isValidIndex(index) {
    return ""
  }
  return arr.data[index]
}

func (arr *Array) Remove(index int) {
  if !arr.isValidIndex(index) {
    return
  }

  if arr.size == 1 {
    arr.data = nil
    arr.size = 0
    return
  }

  newData := make([]string, arr.size-1)
  for i := 0; i < index; i++ {
    newData[i] = arr.data[i]
  }

  for i := index + 1; i < arr.size; i++ {
    newData[i-1] = arr.data[i]
  }

  arr.data = newData
  arr.size--
}

func (arr *Array) Replace(index int, value string) {
  if arr.isValidIndex(index) {
    arr.data[index] = value
  }
}

func (arr *Array) Length() int {
  return arr.size
}

func (arr *Array) Print() {
  for i := 0; i < arr.size; i++ {
    fmt.Printf("%s ", arr.data[i])
  }

  fmt.Println()
}
