package tests

import (
  "os"
  "testing"

  "lab3/core"

  "github.com/stretchr/testify/require"
)

func TestForwardListEmpty(t *testing.T) {
  list := core.NewForwardList()

  require.False(t, list.DeleteHead())
  require.False(t, list.DeleteTail())
  require.False(t, list.DeleteCurrent("a"))
}

func TestForwardListOperations(t *testing.T) {
  list := core.NewForwardList()

  list.AddToTail("b")
  list.AddToTail("temporary")

  require.True(t, list.DeleteTail())
  require.True(t, list.AddBefore("b", "a"))
  require.True(t, list.AddAfter("b", "c"))
  require.False(t, list.AddBefore("missing", "x"))
  require.False(t, list.AddAfter("missing", "x"))

  require.Equal(t, "a b c \n", list.ToString())
  require.Equal(t, "c b a \n", list.ToReverseString())
  require.Equal(t, "b\n", list.IndexString(1))
  require.Equal(t, "", list.IndexString(-1))
  require.Equal(t, "", list.IndexString(3))

  require.True(t, list.AddBefore("c", "x"))
  require.True(t, list.DeleteCurrent("x"))

  list.PrintRegular()
  list.PrintReverse()
  list.PrintIndex(0)
}

func TestForwardListCopy(t *testing.T) {
  list := core.NewForwardList()

  list.AddToTail("a")
  list.AddToTail("b")
  list.AddToTail("c")

  clone := list.Clone()

  require.True(t, clone.DeleteBefore("b"))
  require.True(t, clone.DeleteAfter("b"))
  require.False(t, clone.DeleteBefore("b"))
  require.False(t, clone.DeleteAfter("b"))
  require.True(t, clone.DeleteTail())
  require.False(t, clone.DeleteTail())

  clone = list.Clone()

  require.True(t, clone.DeleteBefore("c"))
  require.Equal(t, "a c \n", clone.ToString())

  clone = list.Clone()

  require.True(t, clone.DeleteCurrent("b"))
  require.True(t, clone.DeleteTail())
  require.Equal(t, "a \n", clone.ToString())
  require.True(t, clone.DeleteCurrent("a"))
  require.Equal(t, "a b c \n", list.ToString())
}

func TestForwardListSerialization(t *testing.T) {
  list := core.NewForwardList()

  list.AddToTail("alpha beta")
  list.AddToTail("строка\nnext")
  list.AddToTail("")

  filename := t.TempDir() + "/forwardList.json"

  require.True(t, list.Serialize(filename))

  restored := core.NewForwardList()
  restored.AddToTail("old")

  require.True(t, restored.Deserialize(filename))

  require.Equal(t, list.ToString(), restored.ToString())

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

  empty := core.NewForwardList()

  require.True(t, empty.Serialize(filename))
  require.True(t, restored.Deserialize(filename))
  require.Equal(t, "\n", restored.ToString())

  require.True(t, list.Serialize(filename))
}
