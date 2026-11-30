package tests

import (
  "os"
  "testing"

  "lab3/core"

  "github.com/stretchr/testify/require"
)

func TestListEmpty(t *testing.T) {
  list := core.NewList()

  require.False(t, list.DelHead())
  require.False(t, list.DelTail())
  require.False(t, list.DelCurrent("a"))
}

func TestListOperations(t *testing.T) {
  list := core.NewList()

  list.AddHead("b")

  require.True(t, list.AddBefore("b", "a"))
  require.True(t, list.AddAfter("b", "c"))
  require.False(t, list.AddBefore("missing", "x"))
  require.False(t, list.AddAfter("missing", "x"))

  list.AddTail("d")

  require.True(t, list.DelAfter("b"))
  require.True(t, list.DelBefore("d"))
  require.Equal(t, "a d \n", list.ToString())
  require.Equal(t, "d a \n", list.ToReverseString())
  require.Equal(t, "d\n", list.IndexString(1))
  require.Equal(t, "", list.IndexString(-1))
  require.Equal(t, "", list.IndexString(5))

  list.PrintRegular()
  list.PrintReverse()
  list.PrintIndex(0)
}

func TestListCopy(t *testing.T) {
  list := core.NewList()

  list.AddTail("a")
  list.AddTail("d")

  clone := list.Clone()

  require.True(t, clone.DelHead())
  require.True(t, clone.DelTail())
  require.False(t, clone.DelTail())
  require.Equal(t, "\n", clone.ToString())

  clone = list.Clone()

  require.True(t, clone.DelCurrent("d"))
  require.False(t, clone.DelAfter("a"))
  require.False(t, clone.DelBefore("a"))
  require.Equal(t, "a \n", clone.ToString())
  require.Equal(t, "d a \n", list.ToReverseString())
}

func TestListSerialization(t *testing.T) {
  list := core.NewList()

  list.AddTail("alpha beta")
  list.AddTail("строка\nnext")
  list.AddTail("")

  filename := t.TempDir() + "/list.json"

  require.True(t, list.Serialize(filename))

  restored := core.NewList()
  restored.AddTail("old")

  require.True(t, restored.Deserialize(filename))

  require.Equal(t, list.ToString(), restored.ToString())
  require.Equal(t, list.ToReverseString(), restored.ToReverseString())

  require.False(t, restored.Deserialize(filename + "/missing"))
  require.Equal(t, list.ToString(), restored.ToString())

  bytes, err := os.ReadFile(filename)

  require.NoError(t, err)
  require.True(t, len(bytes) > 0)

  require.NoError(t, os.WriteFile(filename, bytes[:len(bytes)-1], 0600))
  require.False(t, restored.Deserialize(filename))
  require.Equal(t, list.ToString(), restored.ToString())

  damaged, err := os.Create(filename)

  require.NoError(t, err)
  _, err = damaged.WriteString("invalid")
  require.NoError(t, err)
  require.NoError(t, damaged.Close())
  require.False(t, restored.Deserialize(filename))
  require.Equal(t, list.ToString(), restored.ToString())

  empty := core.NewList()

  require.True(t, empty.Serialize(filename))
  require.True(t, restored.Deserialize(filename))
  require.Equal(t, "\n", restored.ToString())

  require.True(t, list.Serialize(filename))
}
