package tests

import (
  "os"
  "strconv"
  "testing"

  "lab3/core"

  "github.com/stretchr/testify/require"
)

func TestCuckooEmpty(t *testing.T) {
  table := core.NewCuckoo()

  require.False(t, table.Contains("missing"))
  require.False(t, table.Remove("missing"))
  require.Equal(t, "", table.Get("missing"))
}

func TestCuckooOperations(t *testing.T) {
  table := core.NewCuckoo()

  for i := 0; i < 500; i++ {
    require.True(t, table.Add("key" + strconv.Itoa(i), "value" + strconv.Itoa(i)))
  }

  for i := 0; i < 500; i++ {
    key := "key" + strconv.Itoa(i)

    require.True(t, table.Contains(key))
    require.Equal(t, "value" + strconv.Itoa(i), table.Get(key))
    require.True(t, table.Add(key, "updated" + strconv.Itoa(i)))
    require.Equal(t, "updated" + strconv.Itoa(i), table.Get(key))

    if i % 2 == 0 {
      require.True(t, table.Remove(key))
      require.False(t, table.Contains(key))
    }
  }

  for i := 0; i < 500; i++ {
    require.Equal(t, (i % 2 != 0), table.Contains("key" + strconv.Itoa(i)))
    if i % 2 != 0 {
      require.Equal(t, "updated" + strconv.Itoa(i), table.Get("key" + strconv.Itoa(i)))
    }
  }
}

func TestCuckooCopy(t *testing.T) {
  table := core.NewCuckoo()

  require.True(t, table.Add("key1", "original"))

  clone := table.Clone()

  require.Equal(t, "original", clone.Get("key1"))
  require.True(t, clone.Add("key1", "changed"))
  require.Equal(t, "original", table.Get("key1"))
  require.True(t, clone.Remove("key1"))
  require.False(t, clone.Contains("key1"))
  require.True(t, table.Contains("key1"))
  clone = table.Clone()

  require.True(t, clone.Contains("key1"))
  require.Equal(t, "original", clone.Get("key1"))
}

func TestCuckooCollision(t *testing.T) {
  collision := core.NewCuckoo()

  require.True(t, collision.Add("", "first"))
  require.True(t, collision.Add("\x00", "second"))
  require.False(t, collision.Add("\x00\x00", "third"))
  require.True(t, collision.Contains(""))
  require.Equal(t, "first", collision.Get(""))
  require.Equal(t, "second", collision.Get("\x00"))
  require.True(t, collision.Contains("\x00"))
  require.False(t, collision.Contains("\x00\x00"))
}

func TestCuckooSerialization(t *testing.T) {
  table := core.NewCuckoo()

  require.True(t, table.Add("alpha beta", "value with spaces"))
  require.True(t, table.Add("строка\nnext", "значение\nnext"))
  require.True(t, table.Add("", ""))

  filename := t.TempDir() + "/cuckoo.json"

  require.True(t, table.Serialize(filename))

  restored := core.NewCuckoo()
  require.True(t, restored.Add("old", "old value"))

  require.True(t, restored.Deserialize(filename))

  require.True(t, restored.Contains("alpha beta"))
  require.Equal(t, "value with spaces", restored.Get("alpha beta"))
  require.True(t, restored.Contains("строка\nnext"))
  require.Equal(t, "значение\nnext", restored.Get("строка\nnext"))
  require.True(t, restored.Contains(""))
  require.Equal(t, "", restored.Get(""))
  require.False(t, restored.Contains("old"))

  require.False(t, restored.Deserialize(filename + "/missing"))
  require.True(t, restored.Contains("alpha beta"))
  require.Equal(t, "value with spaces", restored.Get("alpha beta"))

  bytes, err := os.ReadFile(filename)

  require.NoError(t, err)
  require.True(t, len(bytes) > 0)

  require.NoError(t, os.WriteFile(filename, bytes[:len(bytes)-1], 0600))
  require.False(t, restored.Deserialize(filename))
  require.True(t, restored.Contains("alpha beta"))
  require.Equal(t, "value with spaces", restored.Get("alpha beta"))

  damaged, err := os.Create(filename)

  require.NoError(t, err)
  _, err = damaged.WriteString("invalid")
  require.NoError(t, err)
  require.NoError(t, damaged.Close())
  require.False(t, restored.Deserialize(filename))
  require.True(t, restored.Contains("alpha beta"))
  require.Equal(t, "value with spaces", restored.Get("alpha beta"))

  empty := core.NewCuckoo()

  require.True(t, empty.Serialize(filename))
  require.True(t, restored.Deserialize(filename))
  require.False(t, restored.Contains("alpha beta"))

  require.True(t, table.Serialize(filename))
}
