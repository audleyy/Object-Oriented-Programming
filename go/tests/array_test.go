package tests

import (
  "os"
  "testing"

  "lab3/core"

  "github.com/stretchr/testify/require"
)

func TestArrayEmpty(t *testing.T) {
  array := core.NewArray()
  emptyCopy := array.Clone()

  require.Equal(t, 0, emptyCopy.Length())

  array.PushIndex(0, "x")

  require.Equal(t, 0, array.Length())
}

func TestArrayOperations(t *testing.T) {
  array := core.NewArray()

  array.PushBack("a")
  array.PushBack("c")
  array.PushIndex(1, "b")
  array.PushIndex(3, "ignored")

  require.Equal(t, 3, array.Length())
  require.Equal(t, "a", array.Get(0))
  require.Equal(t, "b", array.Get(1))
  require.Equal(t, "c", array.Get(2))
  require.Equal(t, "", array.Get(-1))
  require.Equal(t, "", array.Get(3))
  require.Equal(t, "a b c \n", array.ToString())

  array.Print()
}

func TestArrayCopy(t *testing.T) {
  array := core.NewArray()

  array.PushBack("a")
  array.PushBack("b")
  array.PushBack("c")

  clone := array.Clone()
  clone.Replace(0, "z")
  clone.Replace(-1, "ignored")
  clone.Remove(1)

  require.Equal(t, "a", array.Get(0))
  require.Equal(t, 3, array.Length())
  require.Equal(t, "z", clone.Get(0))
  require.Equal(t, "c", clone.Get(1))

  clone = array.Clone()
  clone.Remove(0)
  clone.Remove(0)
  clone.Remove(0)
  clone.Remove(0)

  require.Equal(t, 0, clone.Length())
}

func TestArraySerialization(t *testing.T) {
  array := core.NewArray()

  array.PushBack("alpha beta")
  array.PushBack("строка\nnext")
  array.PushBack("")

  filename := t.TempDir() + "/array.json"

  require.True(t, array.Serialize(filename))

  restored := core.NewArray()
  restored.PushBack("old")

  require.True(t, restored.Deserialize(filename))

  require.Equal(t, array.ToString(), restored.ToString())
  require.Equal(t, 3, restored.Length())
  require.Equal(t, "строка\nnext", restored.Get(1))
  require.Equal(t, "", restored.Get(2))

  require.False(t, restored.Deserialize(filename + "/missing"))
  require.Equal(t, array.ToString(), restored.ToString())

  bytes, err := os.ReadFile(filename)

  require.NoError(t, err)
  require.True(t, len(bytes) > 0)

  require.NoError(t, os.WriteFile(filename, bytes[:len(bytes)-1], 0600))
  require.False(t, restored.Deserialize(filename))
  require.Equal(t, array.ToString(), restored.ToString())

  damaged, err := os.Create(filename)

  require.NoError(t, err)
  _, err = damaged.WriteString("invalid")
  require.NoError(t, err)
  require.NoError(t, damaged.Close())
  require.False(t, restored.Deserialize(filename))
  require.Equal(t, array.ToString(), restored.ToString())

  empty := core.NewArray()

  require.True(t, empty.Serialize(filename))
  require.True(t, restored.Deserialize(filename))
  require.Equal(t, "\n", restored.ToString())

  require.True(t, array.Serialize(filename))
}
