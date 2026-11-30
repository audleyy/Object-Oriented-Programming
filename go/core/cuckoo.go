package core

type cuckooCell struct {
  key      string
  occupied bool
}

type Cuckoo struct {
  capacity int
  size     int
  seed     uint64
  filter   BloomFilter
  first    []cuckooCell
  second   []cuckooCell
}

func newCuckoo(capacity int, seed uint64) *Cuckoo {
  table := &Cuckoo{}
  table.capacity = capacity
  table.seed = seed
  table.filter = *NewBloomFilter(capacity * 16)
  table.first = make([]cuckooCell, capacity)
  table.second = make([]cuckooCell, capacity)
  return table
}

func NewCuckoo() *Cuckoo {
  return newCuckoo(2, 1)
}

func (table *Cuckoo) Clone() *Cuckoo {
  if table.capacity == 0 {
    return NewCuckoo()
  }

  result := newCuckoo(table.capacity, table.seed)
  for i := 0; i < table.capacity; i++ {
    result.first[i] = table.first[i]
    result.second[i] = table.second[i]
    if result.first[i].occupied {
      result.filter.Add(result.first[i].key)
    }
    if result.second[i].occupied {
      result.filter.Add(result.second[i].key)
    }
  }

  result.size = table.size
  return result
}

func (table *Cuckoo) hashIndex(key string, firstTable bool) int {
  const prime uint64 = 1000000007
  multiplier := (table.seed%prime + 31) % prime
  if !firstTable {
    multiplier = (multiplier + 1) % prime
  }

  var hash uint64
  for i := 0; i < len(key); i++ {
    hash = (hash*multiplier + uint64(key[i])) % prime
  }
  return int(hash % uint64(table.capacity))
}

func (table *Cuckoo) findCell(key string) *cuckooCell {
  if !table.filter.MightContain(key) {
    return nil
  }

  first := &table.first[table.hashIndex(key, true)]
  if first.occupied && first.key == key {
    return first
  }

  second := &table.second[table.hashIndex(key, false)]
  if second.occupied && second.key == key {
    return second
  }
  return nil
}

func (table *Cuckoo) Contains(key string) bool {
  return table.findCell(key) != nil
}

func (table *Cuckoo) placeKey(key string) bool {
  const maxSteps = 32
  var visited [maxSteps]*cuckooCell
  firstTable := true
  for step := 0; step < maxSteps; step++ {
    cells := table.first
    if !firstTable {
      cells = table.second
    }

    cell := &cells[table.hashIndex(key, firstTable)]
    oldKey := cell.key
    cell.key = key
    key = oldKey
    if !cell.occupied {
      cell.occupied = true
      return true
    }

    visited[step] = cell
    firstTable = !firstTable
  }

  for step := maxSteps; step > 0; step-- {
    cell := visited[step-1]
    oldKey := cell.key
    cell.key = key
    key = oldKey
  }
  return false
}

func (table *Cuckoo) copyKeysTo(target *Cuckoo) bool {
  for i := 0; i < table.capacity; i++ {
    if table.first[i].occupied && !target.placeKey(table.first[i].key) {
      return false
    }
    if table.second[i].occupied && !target.placeKey(table.second[i].key) {
      return false
    }
  }
  return true
}

func (table *Cuckoo) rebuild(newCapacity int, key string) bool {
  newSeed := table.seed + 2
  const attemptsPerCapacity = 4
  const maxAttempts = 4 * attemptsPerCapacity
  for attempt := 1; attempt <= maxAttempts && newCapacity != 0; attempt++ {
    next := newCuckoo(newCapacity, newSeed)
    if table.copyKeysTo(next) && next.placeKey(key) {
      next.size = table.size + 1
      for i := 0; i < next.capacity; i++ {
        if next.first[i].occupied {
          next.filter.Add(next.first[i].key)
        }
        if next.second[i].occupied {
          next.filter.Add(next.second[i].key)
        }
      }

      table.capacity = next.capacity
      table.size = next.size
      table.seed = next.seed
      table.filter = next.filter
      table.first = next.first
      table.second = next.second
      return true
    }
    newSeed += 2
    if attempt < maxAttempts && attempt%attemptsPerCapacity == 0 {
      newCapacity = doubledCapacity(newCapacity)
    }
  }
  return false
}

func (table *Cuckoo) Add(key string) bool {
  if table.capacity == 0 {
    table.capacity = 2
    table.seed = 1
    table.filter = *NewBloomFilter(table.capacity * 16)
    table.first = make([]cuckooCell, table.capacity)
    table.second = make([]cuckooCell, table.capacity)
  }
  if table.Contains(key) {
    return false
  }
  if table.size+1 > table.capacity*4/5 {
    return table.rebuild(doubledCapacity(table.capacity), key)
  }
  if !table.placeKey(key) {
    return table.rebuild(table.capacity, key)
  }
  table.size++
  table.filter.Add(key)
  return true
}

func (table *Cuckoo) Remove(key string) bool {
  if !table.filter.MightContain(key) {
    return false
  }

  cell := &table.first[table.hashIndex(key, true)]
  if !cell.occupied || cell.key != key {
    cell = &table.second[table.hashIndex(key, false)]
    if !cell.occupied || cell.key != key {
      return false
    }
  }

  cell.key = ""
  cell.occupied = false
  table.size--
  return true
}
