package tests

import (
  "os"
  "testing"

  "lab3/core"

  "github.com/stretchr/testify/require"
)

func TestRedBlackTreeOperations(t *testing.T) {
  tree := core.NewRedBlackTree()

  require.True(t, tree.Valid())
  require.False(t, tree.Remove(0))
  require.False(t, tree.Contains(0))

  require.True(t, tree.Insert(20))
  require.True(t, tree.Insert(10))
  require.True(t, tree.Insert(30))
  require.False(t, tree.Insert(20))
  require.Equal(t, "20(B) 10(R) 30(R) \n", tree.ToString())

  tree.Print()

  require.True(t, tree.Remove(20))
  require.True(t, tree.Remove(10))
  require.True(t, tree.Remove(30))
  require.True(t, tree.Valid())
}

func TestRedBlackTreeRandom(t *testing.T) {
  tree := core.NewRedBlackTree()

  var expected [501]bool
  random := 42

  for i := 0; i < 10000; i++ {
    random = (random * 25173 + 13849) % 65536
    value := random % 501 - 250

    random = (random * 25173 + 13849) % 65536

    if random / 256 % 2 == 0 {
      require.Equal(t, !expected[value+250], tree.Insert(value))
      expected[value+250] = true
    } else {
      require.Equal(t, expected[value+250], tree.Remove(value))
      expected[value+250] = false
    }

    require.True(t, tree.Valid())
    require.Equal(t, expected[value+250], tree.Contains(value))
  }

  clone := tree.Clone()

  require.True(t, clone.Valid())

  for i := -250; i <= 250; i++ {
    require.Equal(t, expected[i+250], clone.Contains(i))
  }

  require.True(t, clone.Insert(-1000))
  require.False(t, tree.Contains(-1000))
  clone = tree.Clone()

  require.False(t, clone.Contains(-1000))

  for i := -250; i <= 250; i++ {
    if expected[i+250] {
      require.True(t, clone.Remove(i))
      require.True(t, clone.Valid())
    }
  }

  require.False(t, clone.Remove(0))
  require.True(t, clone.Valid())
  require.Equal(t, "\n", clone.ToString())
}

func TestRedBlackTreeSerialization(t *testing.T) {
  tree := core.NewRedBlackTree()

  tree.Insert(20)
  tree.Insert(10)
  tree.Insert(30)
  tree.Insert(-5)
  tree.Insert(0)
  tree.Insert(-2147483648)
  tree.Insert(2147483647)

  filename := t.TempDir() + "/BRTree.json"

  require.True(t, tree.Serialize(filename))

  restored := core.NewRedBlackTree()
  restored.Insert(99)

  require.True(t, restored.Deserialize(filename))

  require.True(t, restored.Valid())
  require.Equal(t, tree.ToString(), restored.ToString())
  require.True(t, restored.Contains(-2147483648))

  require.False(t, restored.Deserialize(filename + "/missing"))
  require.Equal(t, tree.ToString(), restored.ToString())

  bytes, err := os.ReadFile(filename)

  require.NoError(t, err)
  require.True(t, len(bytes) > 0)

  require.NoError(t, os.WriteFile(filename, bytes[:len(bytes)-1], 0600))
  require.False(t, restored.Deserialize(filename))
  require.Equal(t, tree.ToString(), restored.ToString())

  damaged, err := os.Create(filename)

  require.NoError(t, err)
  _, err = damaged.WriteString("invalid")
  require.NoError(t, err)
  require.NoError(t, damaged.Close())
  require.False(t, restored.Deserialize(filename))
  require.Equal(t, tree.ToString(), restored.ToString())

  empty := core.NewRedBlackTree()

  require.True(t, empty.Serialize(filename))
  require.True(t, restored.Deserialize(filename))
  require.True(t, restored.Valid())
  require.False(t, restored.Contains(20))

  require.True(t, tree.Serialize(filename))
}
