package core

type cuckooCell struct {
  key      string
  value    string
  occupied bool
}

type Cuckoo struct {
  capacity int
  size     int
  seed     uint
  filter   BloomFilter
  first    []cuckooCell
  second   []cuckooCell
}

func newCuckoo(capacity int, seed uint) *Cuckoo {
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
  var prime uint = 1000000007
  multiplier := (table.seed%prime + 31) % prime

  if !firstTable {
    multiplier = (multiplier + 1) % prime
  }

  var hash uint

  for i := 0; i < len(key); i++ {
    hash = (hash*multiplier + uint(key[i])) % prime
  }

  return int(hash % uint(table.capacity))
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

func (table *Cuckoo) Get(key string) string {
  cell := table.findCell(key)

  if cell == nil {
    return ""
  }

  return cell.value
}

func (table *Cuckoo) placeEntry(key string, value string) bool {
  var visited [32]*cuckooCell
  firstTable := true

  for step := 0; step < 32; step++ {
    cells := table.first

    if !firstTable {
      cells = table.second
    }

    cell := &cells[table.hashIndex(key, firstTable)]
    oldKey := cell.key
    oldValue := cell.value

    cell.key = key
    cell.value = value
    key = oldKey
    value = oldValue

    if !cell.occupied {
      cell.occupied = true

      return true
    }

    visited[step] = cell
    firstTable = !firstTable
  }

  for step := 32; step > 0; step-- {
    cell := visited[step-1]
    oldKey := cell.key
    oldValue := cell.value

    cell.key = key
    cell.value = value
    key = oldKey
    value = oldValue
  }

  return false
}

func (table *Cuckoo) copyEntriesTo(target *Cuckoo) bool {
  for i := 0; i < table.capacity; i++ {
    if table.first[i].occupied && !target.placeEntry(table.first[i].key, table.first[i].value) {
      return false
    }

    if table.second[i].occupied && !target.placeEntry(table.second[i].key, table.second[i].value) {
      return false
    }
  }

  return true
}

func (table *Cuckoo) rebuild(newCapacity int, key string, value string) bool {
  newSeed := table.seed + 2

  for attempt := 1; attempt <= 16 && newCapacity != 0; attempt++ {
    next := newCuckoo(newCapacity, newSeed)

    if table.copyEntriesTo(next) && next.placeEntry(key, value) {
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

    if attempt < 16 && attempt%4 == 0 {
      newCapacity = doubledCapacity(newCapacity)
    }
  }

  return false
}

func (table *Cuckoo) Add(key string, value string) bool {
  if table.capacity == 0 {
    table.capacity = 2
    table.seed = 1
    table.filter = *NewBloomFilter(table.capacity * 16)
    table.first = make([]cuckooCell, table.capacity)
    table.second = make([]cuckooCell, table.capacity)
  }

  cell := table.findCell(key)

  if cell != nil {
    cell.value = value

    return true
  }

  if table.size+1 > table.capacity*4/5 {
    return table.rebuild(doubledCapacity(table.capacity), key, value)
  }

  if !table.placeEntry(key, value) {
    return table.rebuild(table.capacity, key, value)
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
  cell.value = ""
  cell.occupied = false
  table.size--

  return true
}
