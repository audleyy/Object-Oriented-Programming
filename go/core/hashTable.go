package core

import "math"

type HashTable interface {
  Add(key string) bool
  Contains(key string) bool
  Remove(key string) bool
}

func doubledCapacity(capacity int) int {
  if capacity <= 0 || capacity > math.MaxInt/32 {
    return 0
  }
  return capacity * 2
}
