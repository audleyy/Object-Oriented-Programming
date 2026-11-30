package core

type HashTable interface {
  Serializable
  Add(key string, value string) bool
  Get(key string) string
  Contains(key string) bool
  Remove(key string) bool
}

func doubledCapacity(capacity int) int {
  bitCount := capacity * 32

  if capacity <= 0 || bitCount / 32 != capacity {
    return 0
  }

  return capacity * 2
}
