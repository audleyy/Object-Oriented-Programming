package core

type chainNode struct {
  key  string
  next *chainNode
}

type Chaining struct {
  capacity int
  size     int
  filter   BloomFilter
  buckets  []*chainNode
}

func newChaining(capacity int) *Chaining {
  table := &Chaining{}

  table.capacity = capacity
  table.buckets = make([]*chainNode, capacity)
  table.filter = *NewBloomFilter(capacity * 16)

  return table
}

func NewChaining() *Chaining {
  return newChaining(4)
}

func (table *Chaining) Clone() *Chaining {
  if table.capacity == 0 {
    return NewChaining()
  }

  result := newChaining(table.capacity)

  for i := 0; i < table.capacity; i++ {
    for node := table.buckets[i]; node != nil; node = node.next {
      result.buckets[i] = &chainNode{node.key, result.buckets[i]}
      result.filter.Add(node.key)
    }
  }

  result.size = table.size

  return result
}

func (table *Chaining) hashIndex(key string, capacity int) int {
  var hash uint

  for i := 0; i < len(key); i++ {
    hash = hash*31 + uint(key[i])
  }

  return int(hash % uint(capacity))
}

func (table *Chaining) Contains(key string) bool {
  if !table.filter.MightContain(key) {
    return false
  }

  index := table.hashIndex(key, table.capacity)
  current := table.buckets[index]

  for current != nil {
    if current.key == key {
      return true
    }

    current = current.next
  }

  return false
}

func (table *Chaining) rehash() bool {
  capacity := doubledCapacity(table.capacity)

  if capacity == 0 {
    return false
  }

  expanded := newChaining(capacity)

  for i := 0; i < table.capacity; i++ {
    for table.buckets[i] != nil {
      node := table.buckets[i]

      table.buckets[i] = node.next
      index := table.hashIndex(node.key, capacity)

      node.next = expanded.buckets[index]
      expanded.buckets[index] = node
      expanded.filter.Add(node.key)
    }
  }

  expanded.size = table.size
  table.capacity = expanded.capacity
  table.size = expanded.size
  table.filter = expanded.filter
  table.buckets = expanded.buckets

  return true
}

func (table *Chaining) Add(key string) bool {
  if table.capacity == 0 {
    table.capacity = 4
    table.buckets = make([]*chainNode, table.capacity)
    table.filter = *NewBloomFilter(table.capacity * 16)
  }

  if table.Contains(key) {
    return false
  }

  if table.size+1 > table.capacity*3/4 && !table.rehash() {
    return false
  }

  index := table.hashIndex(key, table.capacity)

  table.buckets[index] = &chainNode{key, table.buckets[index]}
  table.size++
  table.filter.Add(key)

  return true
}

func (table *Chaining) Remove(key string) bool {
  if !table.filter.MightContain(key) {
    return false
  }

  index := table.hashIndex(key, table.capacity)
  var previous *chainNode
  current := table.buckets[index]

  for current != nil && current.key != key {
    previous = current
    current = current.next
  }

  if current == nil {
    return false
  }

  if previous == nil {
    table.buckets[index] = current.next
  } else {
    previous.next = current.next
  }

  table.size--

  return true
}
