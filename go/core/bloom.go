package core

type BloomFilter struct {
  bitCount int
  bits     []bool
}

func NewBloomFilter(bitCount int) *BloomFilter {
  if bitCount < 0 {
    panic("negative bloom size")
  }

  filter := &BloomFilter{}

  filter.bitCount = bitCount
  filter.bits = make([]bool, bitCount)

  return filter
}

func (filter *BloomFilter) Clone() *BloomFilter {
  result := NewBloomFilter(filter.bitCount)

  for i := 0; i < filter.bitCount; i++ {
    result.bits[i] = filter.bits[i]
  }

  return result
}

func (filter *BloomFilter) calculateHashes(key string) (uint, uint) {
  var first uint
  var second uint

  for i := 0; i < len(key); i++ {
    symbol := uint(key[i])

    first = first*31 + symbol
    second = second*37 + symbol
  }

  first ^= first >> 16
  second ^= second >> 16
  second = second*2 + 1

  return first, second
}

func (filter *BloomFilter) Add(key string) {
  if filter.bitCount == 0 {
    return
  }

  first, second := filter.calculateHashes(key)

  for i := uint(0); i < 3; i++ {
    index := (first + i*second) % uint(filter.bitCount)

    filter.bits[index] = true
  }
}

func (filter *BloomFilter) MightContain(key string) bool {
  if filter.bitCount == 0 {
    return false
  }

  first, second := filter.calculateHashes(key)

  for i := uint(0); i < 3; i++ {
    index := (first + i*second) % uint(filter.bitCount)

    if !filter.bits[index] {
      return false
    }
  }

  return true
}
