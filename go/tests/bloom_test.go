package tests

import (
  "os"
  "testing"

  "lab3/core"

  "github.com/stretchr/testify/require"
)

func TestBloomFilterEmpty(t *testing.T) {
  empty := core.NewBloomFilter(0)
  empty.Add("a")

  require.False(t, empty.MightContain("a"))
}

func TestBloomFilterOperations(t *testing.T) {
  filter := core.NewBloomFilter(128)

  require.False(t, filter.MightContain("a"))

  filter.Add("a")

  require.True(t, filter.MightContain("a"))
}

func TestBloomFilterCopy(t *testing.T) {
  filter := core.NewBloomFilter(128)
  filter.Add("a")
  empty := core.NewBloomFilter(0)

  clone := filter.Clone()

  require.True(t, clone.MightContain("a"))
  empty = clone.Clone()

  require.True(t, empty.MightContain("a"))

  clone.Add("other")

  require.True(t, clone.MightContain("other"))
  require.False(t, filter.MightContain("other"))
}

func TestBloomFilterSerialization(t *testing.T) {
  filter := core.NewBloomFilter(128)

  filter.Add("alpha beta")
  filter.Add("строка\nnext")
  filter.Add("")

  filename := t.TempDir() + "/bloom.json"

  require.True(t, filter.Serialize(filename))

  restored := core.NewBloomFilter(128)
  restored.Add("old")

  require.True(t, restored.Deserialize(filename))

  require.True(t, restored.MightContain("alpha beta"))
  require.True(t, restored.MightContain("строка\nnext"))
  require.True(t, restored.MightContain(""))

  require.False(t, restored.Deserialize(filename + "/missing"))
  require.True(t, restored.MightContain("alpha beta"))

  bytes, err := os.ReadFile(filename)

  require.NoError(t, err)
  require.True(t, len(bytes) > 0)

  require.NoError(t, os.WriteFile(filename, bytes[:len(bytes)-1], 0600))
  require.False(t, restored.Deserialize(filename))
  require.True(t, restored.MightContain("alpha beta"))

  damaged, err := os.Create(filename)

  require.NoError(t, err)
  _, err = damaged.WriteString("invalid")
  require.NoError(t, err)
  require.NoError(t, damaged.Close())
  require.False(t, restored.Deserialize(filename))
  require.True(t, restored.MightContain("alpha beta"))

  empty := core.NewBloomFilter(0)

  require.True(t, empty.Serialize(filename))
  require.True(t, restored.Deserialize(filename))
  require.False(t, restored.MightContain("alpha beta"))

  require.True(t, filter.Serialize(filename))
}
