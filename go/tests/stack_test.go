package tests

import (
  "os"
  "testing"

  "lab3/core"

  "github.com/stretchr/testify/require"
)

func TestStackEmpty(t *testing.T) {
  stack := core.NewStack()

  require.False(t, stack.Pop())
  require.True(t, stack.IsEmpty())
}

func TestStackOperations(t *testing.T) {
  stack := core.NewStack()

  stack.Push("a")
  stack.Push("b")

  require.Equal(t, "b a \n", stack.ToString())

  require.True(t, stack.Pop())
  require.Equal(t, "a \n", stack.ToString())

  stack.Print()
}

func TestStackCopy(t *testing.T) {
  stack := core.NewStack()

  stack.Push("a")
  stack.Push("b")

  clone := stack.Clone()

  require.True(t, clone.Pop())
  require.Equal(t, "a \n", clone.ToString())
  require.Equal(t, "b a \n", stack.ToString())

  clone = stack.Clone()

  require.Equal(t, "b a \n", clone.ToString())

  require.True(t, stack.Pop())
  require.True(t, stack.Pop())
  require.True(t, stack.IsEmpty())
  require.False(t, stack.Pop())
}

func TestStackSerialization(t *testing.T) {
  stack := core.NewStack()

  stack.Push("alpha beta")
  stack.Push("строка\nnext")
  stack.Push("")

  filename := t.TempDir() + "/stack.json"

  require.True(t, stack.Serialize(filename))

  restored := core.NewStack()
  restored.Push("old")

  require.True(t, restored.Deserialize(filename))

  require.Equal(t, stack.ToString(), restored.ToString())
  require.True(t, restored.Pop())
  require.Equal(t, "строка\nnext alpha beta \n", restored.ToString())
  require.True(t, restored.Deserialize(filename))

  require.False(t, restored.Deserialize(filename + "/missing"))
  require.Equal(t, stack.ToString(), restored.ToString())

  bytes, err := os.ReadFile(filename)

  require.NoError(t, err)
  require.True(t, len(bytes) > 0)

  require.NoError(t, os.WriteFile(filename, bytes[:len(bytes)-1], 0600))
  require.False(t, restored.Deserialize(filename))
  require.Equal(t, stack.ToString(), restored.ToString())

  damaged, err := os.Create(filename)

  require.NoError(t, err)
  _, err = damaged.WriteString("invalid")
  require.NoError(t, err)
  require.NoError(t, damaged.Close())
  require.False(t, restored.Deserialize(filename))
  require.Equal(t, stack.ToString(), restored.ToString())

  empty := core.NewStack()

  require.True(t, empty.Serialize(filename))
  require.True(t, restored.Deserialize(filename))
  require.Equal(t, "\n", restored.ToString())

  require.True(t, stack.Serialize(filename))
}
