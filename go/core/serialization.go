package core

import (
  "encoding/json"
  "os"
  "unicode/utf8"
)

type Serializable interface {
  Serialize(filename string) bool
  Deserialize(filename string) bool
}

type stringFile struct {
  Type string
  Values []string
}

func saveJSON(filename string, value interface{}) bool {
  data, err := json.MarshalIndent(value, "", "  ")

  if err != nil {
    return false
  }

  return os.WriteFile(filename, data, 0600) == nil
}

func loadJSON(filename string, value interface{}) bool {
  info, err := os.Stat(filename)

  if err != nil || !info.Mode().IsRegular() {
    return false
  }

  data, err := os.ReadFile(filename)

  if err != nil || !utf8.Valid(data) {
    return false
  }

  return json.Unmarshal(data, value) == nil
}

func saveStrings(filename string, name string, values []string) bool {
  for _, value := range values {
    if !utf8.ValidString(value) {
      return false
    }
  }

  return saveJSON(filename, stringFile{name, values})
}

func loadStrings(filename string, name string) ([]string, bool) {
  var data stringFile

  if !loadJSON(filename, &data) || data.Type != name || data.Values == nil {
    return nil, false
  }

  return data.Values, true
}

func (arr *Array) Serialize(filename string) bool {
  values := make([]string, arr.size)

  for i := 0; i < arr.size; i++ {
    values[i] = arr.data[i]
  }

  return saveStrings(filename, "array", values)
}

func (arr *Array) Deserialize(filename string) bool {
  values, ok := loadStrings(filename, "array")

  if !ok {
    return false
  }

  arr.data = values
  arr.size = len(values)

  return true
}

func (list *ForwardList) Serialize(filename string) bool {
  values := make([]string, 0)

  for node := list.head; node != nil; node = node.next {
    values = append(values, node.value)
  }

  return saveStrings(filename, "forwardList", values)
}

func (list *ForwardList) Deserialize(filename string) bool {
  values, ok := loadStrings(filename, "forwardList")

  if !ok {
    return false
  }

  restored := NewForwardList()
  var last *forwardNode

  for _, value := range values {
    node := &forwardNode{value, nil}

    if last == nil {
      restored.head = node
    } else {
      last.next = node
    }

    last = node
  }

  *list = *restored

  return true
}

func (list *List) Serialize(filename string) bool {
  values := make([]string, 0)

  for node := list.head; node != nil; node = node.next {
    values = append(values, node.value)
  }

  return saveStrings(filename, "list", values)
}

func (list *List) Deserialize(filename string) bool {
  values, ok := loadStrings(filename, "list")

  if !ok {
    return false
  }

  restored := NewList()

  for _, value := range values {
    restored.AddTail(value)
  }

  *list = *restored

  return true
}

func (stack *Stack) Serialize(filename string) bool {
  values := make([]string, 0)

  for node := stack.head; node != nil; node = node.next {
    values = append(values, node.value)
  }

  return saveStrings(filename, "stack", values)
}

func (stack *Stack) Deserialize(filename string) bool {
  values, ok := loadStrings(filename, "stack")

  if !ok {
    return false
  }

  restored := NewStack()

  for i := len(values) - 1; i >= 0; i-- {
    restored.Push(values[i])
  }

  *stack = *restored

  return true
}

func (queue *Queue) Serialize(filename string) bool {
  values := make([]string, 0)

  for node := queue.head; node != nil; node = node.next {
    values = append(values, node.value)
  }

  return saveStrings(filename, "queue", values)
}

func (queue *Queue) Deserialize(filename string) bool {
  values, ok := loadStrings(filename, "queue")

  if !ok {
    return false
  }

  restored := NewQueue()

  for _, value := range values {
    restored.Enqueue(value)
  }

  *queue = *restored

  return true
}

type entryRecord struct {
  Key string
  Value string
}

type chainingFile struct {
  Type string
  Entries []entryRecord
}

func (table *Chaining) Serialize(filename string) bool {
  entries := make([]entryRecord, 0)

  for i := 0; i < table.capacity; i++ {
    for node := table.buckets[i]; node != nil; node = node.next {
      if !utf8.ValidString(node.key) || !utf8.ValidString(node.value) {
        return false
      }

      entries = append(entries, entryRecord{node.key, node.value})
    }
  }

  return saveJSON(filename, chainingFile{"chaining-kv", entries})
}

func (table *Chaining) Deserialize(filename string) bool {
  var data chainingFile

  if !loadJSON(filename, &data) || data.Type != "chaining-kv" || data.Entries == nil {
    return false
  }

  restored := NewChaining()

  for _, entry := range data.Entries {
    if restored.Contains(entry.Key) || !restored.Add(entry.Key, entry.Value) {
      return false
    }
  }

  *table = *restored

  return true
}

type bloomFile struct {
  Type string
  Bits []bool
}

func (filter *BloomFilter) Serialize(filename string) bool {
  bits := make([]bool, filter.bitCount)

  for i := 0; i < filter.bitCount; i++ {
    bits[i] = filter.bits[i]
  }

  return saveJSON(filename, bloomFile{"bloom", bits})
}

func (filter *BloomFilter) Deserialize(filename string) bool {
  var data bloomFile

  if !loadJSON(filename, &data) || data.Type != "bloom" || data.Bits == nil {
    return false
  }

  filter.bits = data.Bits
  filter.bitCount = len(data.Bits)

  return true
}

type treeRecord struct {
  Color int
  Value int
  Left *treeRecord
  Right *treeRecord
}

type treeFile struct {
  Type string
  Root *treeRecord
}

func (tree *RedBlackTree) writeSubtree(node *treeNode) *treeRecord {
  if node == nil {
    return &treeRecord{}
  }

  color := 2

  if node.isRed {
    color = 1
  }

  return &treeRecord{color, node.value, tree.writeSubtree(node.left), tree.writeSubtree(node.right)}
}

func (tree *RedBlackTree) readSubtree(record *treeRecord, depth int) (*treeNode, bool) {
  if record == nil || depth > 64 || record.Color < 0 || record.Color > 2 {
    return nil, false
  }

  if record.Color == 0 {
    return nil, record.Left == nil && record.Right == nil && record.Value == 0
  }

  left, ok := tree.readSubtree(record.Left, depth + 1)

  if !ok {
    return nil, false
  }

  right, ok := tree.readSubtree(record.Right, depth + 1)

  if !ok {
    return nil, false
  }

  return &treeNode{record.Value, record.Color == 1, left, right}, true
}

func (tree *RedBlackTree) Serialize(filename string) bool {
  return saveJSON(filename, treeFile{"tree", tree.writeSubtree(tree.root)})
}

func (tree *RedBlackTree) Deserialize(filename string) bool {
  var data treeFile

  if !loadJSON(filename, &data) || data.Type != "tree" {
    return false
  }

  restored := NewRedBlackTree()
  root, ok := restored.readSubtree(data.Root, 0)

  if !ok {
    return false
  }

  restored.root = root

  if !restored.Valid() {
    return false
  }

  *tree = *restored

  return true
}

type cellRecord struct {
  Key string
  Value string
  Occupied bool
}

type cuckooFile struct {
  Type string
  Capacity int
  Seed uint
  First []cellRecord
  Second []cellRecord
}

func (table *Cuckoo) Serialize(filename string) bool {
  if table.capacity == 0 {
    empty := NewCuckoo()

    return empty.Serialize(filename)
  }

  first := make([]cellRecord, table.capacity)
  second := make([]cellRecord, table.capacity)

  for i := 0; i < table.capacity; i++ {
    if !utf8.ValidString(table.first[i].key) || !utf8.ValidString(table.second[i].key) ||
       !utf8.ValidString(table.first[i].value) || !utf8.ValidString(table.second[i].value) {
      return false
    }

    first[i] = cellRecord{table.first[i].key, table.first[i].value, table.first[i].occupied}
    second[i] = cellRecord{table.second[i].key, table.second[i].value, table.second[i].occupied}
  }

  return saveJSON(filename, cuckooFile{"cuckoo-kv", table.capacity, table.seed, first, second})
}

func (table *Cuckoo) restoreCells(records []cellRecord, cells []cuckooCell, firstTable bool) bool {
  for i, record := range records {
    if !record.Occupied {
      if record.Key != "" || record.Value != "" {
        return false
      }
      continue
    }

    if table.hashIndex(record.Key, firstTable) != i || table.Contains(record.Key) {
      return false
    }

    cells[i] = cuckooCell{record.Key, record.Value, true}
    table.filter.Add(record.Key)
    table.size++
  }

  return true
}

func (table *Cuckoo) Deserialize(filename string) bool {
  var data cuckooFile

  if !loadJSON(filename, &data) || data.Type != "cuckoo-kv" {
    return false
  }

  if data.Capacity < 2 || data.Capacity & (data.Capacity - 1) != 0 {
    return false
  }

  bitCount := data.Capacity * 16

  if bitCount / 16 != data.Capacity {
    return false
  }

  if len(data.First) != data.Capacity || len(data.Second) != data.Capacity {
    return false
  }

  restored := newCuckoo(data.Capacity, data.Seed)

  if !restored.restoreCells(data.First, restored.first, true) || !restored.restoreCells(data.Second, restored.second, false) {
    return false
  }

  if restored.size > restored.capacity * 4 / 5 {
    return false
  }

  *table = *restored

  return true
}
