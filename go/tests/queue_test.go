package tests

import (
  "os"
  "testing"

  "lab3/core"

  "github.com/stretchr/testify/require"
)

func TestQueueEmpty(t *testing.T) {
  queue := core.NewQueue()

  require.False(t, queue.Dequeue())
}

func TestQueueOperations(t *testing.T) {
  queue := core.NewQueue()

  queue.Enqueue("a")
  queue.Enqueue("b")

  require.Equal(t, "a b \n", queue.ToString())

  require.True(t, queue.Dequeue())
  require.Equal(t, "b \n", queue.ToString())

  queue.Print()
}

func TestQueueCopy(t *testing.T) {
  queue := core.NewQueue()

  queue.Enqueue("a")
  queue.Enqueue("b")

  clone := queue.Clone()

  require.True(t, clone.Dequeue())
  require.Equal(t, "b \n", clone.ToString())
  require.Equal(t, "a b \n", queue.ToString())

  clone = queue.Clone()

  require.Equal(t, "a b \n", clone.ToString())

  require.True(t, queue.Dequeue())
  require.True(t, queue.Dequeue())
  require.False(t, queue.Dequeue())

  queue.Enqueue("c")

  require.Equal(t, "c \n", queue.ToString())
}

func TestQueueSerialization(t *testing.T) {
  queue := core.NewQueue()

  queue.Enqueue("alpha beta")
  queue.Enqueue("строка\nnext")
  queue.Enqueue("")

  filename := t.TempDir() + "/queue.json"

  require.True(t, queue.Serialize(filename))

  restored := core.NewQueue()
  restored.Enqueue("old")

  require.True(t, restored.Deserialize(filename))

  require.Equal(t, queue.ToString(), restored.ToString())

  require.False(t, restored.Deserialize(filename + "/missing"))
  require.Equal(t, queue.ToString(), restored.ToString())

  bytes, err := os.ReadFile(filename)

  require.NoError(t, err)
  require.True(t, len(bytes) > 0)

  require.NoError(t, os.WriteFile(filename, bytes[:len(bytes)-1], 0600))
  require.False(t, restored.Deserialize(filename))
  require.Equal(t, queue.ToString(), restored.ToString())

  damaged, err := os.Create(filename)

  require.NoError(t, err)
  _, err = damaged.WriteString("invalid")
  require.NoError(t, err)
  require.NoError(t, damaged.Close())
  require.False(t, restored.Deserialize(filename))
  require.Equal(t, queue.ToString(), restored.ToString())

  empty := core.NewQueue()

  require.True(t, empty.Serialize(filename))
  require.True(t, restored.Deserialize(filename))
  require.Equal(t, "\n", restored.ToString())

  require.True(t, queue.Serialize(filename))
}
