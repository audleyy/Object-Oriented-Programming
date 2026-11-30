package core

import "fmt"

type treeNode struct {
  value int
  isRed bool
  left  *treeNode
  right *treeNode
}

type RedBlackTree struct {
  root *treeNode
}

func NewRedBlackTree() *RedBlackTree {
  return &RedBlackTree{}
}

func (tree *RedBlackTree) copySubtree(node *treeNode) *treeNode {
  if node == nil {
    return nil
  }

  result := &treeNode{node.value, node.isRed, nil, nil}

  result.left = tree.copySubtree(node.left)
  result.right = tree.copySubtree(node.right)

  return result
}

func (tree *RedBlackTree) Clone() *RedBlackTree {
  result := NewRedBlackTree()

  result.root = tree.copySubtree(tree.root)

  return result
}

func (tree *RedBlackTree) isRed(node *treeNode) bool {
  return node != nil && node.isRed
}

func (tree *RedBlackTree) rotateLeft(subtreeRoot **treeNode) {
  node := *subtreeRoot

  if node == nil || node.right == nil {
    return
  }

  newRoot := node.right
  subtree := newRoot.left

  newRoot.left = node
  node.right = subtree

  *subtreeRoot = newRoot
}

func (tree *RedBlackTree) rotateRight(subtreeRoot **treeNode) {
  node := *subtreeRoot

  if node == nil || node.left == nil {
    return
  }

  newRoot := node.left
  subtree := newRoot.right

  newRoot.right = node
  node.left = subtree

  *subtreeRoot = newRoot
}

func (tree *RedBlackTree) balance(subtreeRoot **treeNode) {
  node := *subtreeRoot

  if node == nil || tree.isRed(node) {
    return
  }

  if tree.isRed(node.left) && tree.isRed(node.left.left) {
    tree.rotateRight(subtreeRoot)
  } else if tree.isRed(node.left) && tree.isRed(node.left.right) {
    tree.rotateLeft(&node.left)
    tree.rotateRight(subtreeRoot)
  } else if tree.isRed(node.right) && tree.isRed(node.right.right) {
    tree.rotateLeft(subtreeRoot)
  } else if tree.isRed(node.right) && tree.isRed(node.right.left) {
    tree.rotateRight(&node.right)
    tree.rotateLeft(subtreeRoot)
  } else {
    return
  }

  node = *subtreeRoot
  node.isRed = true
  node.left.isRed = false
  node.right.isRed = false
}

func (tree *RedBlackTree) insertRecursive(subtreeRoot **treeNode, value int) bool {
  node := *subtreeRoot

  if node == nil {
    *subtreeRoot = &treeNode{value, true, nil, nil}

    return true
  }

  if value == node.value {
    return false
  }

  child := &node.right

  if value < node.value {
    child = &node.left
  }

  if !tree.insertRecursive(child, value) {
    return false
  }

  tree.balance(subtreeRoot)

  return true
}

func (tree *RedBlackTree) Insert(value int) bool {
  if !tree.insertRecursive(&tree.root, value) {
    return false
  }

  tree.root.isRed = false

  return true
}

func (tree *RedBlackTree) balanceAfterDeleteLeft(subtreeRoot **treeNode) bool {
  node := *subtreeRoot
  sibling := node.right

  if tree.isRed(sibling) {
    sibling.isRed = false
    node.isRed = true
    tree.rotateLeft(subtreeRoot)
    tree.balanceAfterDeleteLeft(&(*subtreeRoot).left)

    return false
  }

  if sibling == nil || (!tree.isRed(sibling.left) && !tree.isRed(sibling.right)) {
    if sibling != nil {
      sibling.isRed = true
    }

    if tree.isRed(node) {
      node.isRed = false

      return false
    }

    return true
  }

  if !tree.isRed(sibling.right) {
    sibling.left.isRed = false
    sibling.isRed = true
    tree.rotateRight(&node.right)
    sibling = node.right
  }

  sibling.isRed = node.isRed
  node.isRed = false
  sibling.right.isRed = false
  tree.rotateLeft(subtreeRoot)

  return false
}

func (tree *RedBlackTree) balanceAfterDeleteRight(subtreeRoot **treeNode) bool {
  node := *subtreeRoot
  sibling := node.left

  if tree.isRed(sibling) {
    sibling.isRed = false
    node.isRed = true
    tree.rotateRight(subtreeRoot)
    tree.balanceAfterDeleteRight(&(*subtreeRoot).right)

    return false
  }

  if sibling == nil || (!tree.isRed(sibling.left) && !tree.isRed(sibling.right)) {
    if sibling != nil {
      sibling.isRed = true
    }

    if tree.isRed(node) {
      node.isRed = false

      return false
    }

    return true
  }

  if !tree.isRed(sibling.left) {
    sibling.right.isRed = false
    sibling.isRed = true
    tree.rotateLeft(&node.left)
    sibling = node.left
  }

  sibling.isRed = node.isRed
  node.isRed = false
  sibling.left.isRed = false
  tree.rotateRight(subtreeRoot)

  return false
}

func (tree *RedBlackTree) removeRecursive(subtreeRoot **treeNode, value int, blackHeightDecreased *bool) bool {
  node := *subtreeRoot

  if node == nil {
    *blackHeightDecreased = false

    return false
  }

  var removed bool

  if value < node.value {
    removed = tree.removeRecursive(&node.left, value, blackHeightDecreased)

    if *blackHeightDecreased {
      *blackHeightDecreased = tree.balanceAfterDeleteLeft(subtreeRoot)
    }
  } else if value > node.value {
    removed = tree.removeRecursive(&node.right, value, blackHeightDecreased)

    if *blackHeightDecreased {
      *blackHeightDecreased = tree.balanceAfterDeleteRight(subtreeRoot)
    }
  } else if node.left != nil && node.right != nil {
    next := node.right

    for next.left != nil {
      next = next.left
    }

    node.value = next.value
    removed = tree.removeRecursive(&node.right, next.value, blackHeightDecreased)

    if *blackHeightDecreased {
      *blackHeightDecreased = tree.balanceAfterDeleteRight(subtreeRoot)
    }
  } else {
    if node.left != nil {
      *subtreeRoot = node.left
    } else {
      *subtreeRoot = node.right
    }

    *blackHeightDecreased = !node.isRed

    if *blackHeightDecreased && tree.isRed(*subtreeRoot) {
      (*subtreeRoot).isRed = false
      *blackHeightDecreased = false
    }

    return true
  }

  return removed
}

func (tree *RedBlackTree) Remove(value int) bool {
  blackHeightDecreased := false
  removed := tree.removeRecursive(&tree.root, value, &blackHeightDecreased)

  if tree.root != nil {
    tree.root.isRed = false
  }

  return removed
}

func (tree *RedBlackTree) Contains(value int) bool {
  current := tree.root

  for current != nil {
    if value == current.value {
      return true
    }

    if value < current.value {
      current = current.left
    } else {
      current = current.right
    }
  }

  return false
}

func (tree *RedBlackTree) blackHeight(node *treeNode, min, max *int) int {
  if node == nil {
    return 1
  }

  if min != nil && node.value <= *min {
    return -1
  }

  if max != nil && node.value >= *max {
    return -1
  }

  if node.isRed && (tree.isRed(node.left) || tree.isRed(node.right)) {
    return -1
  }

  left := tree.blackHeight(node.left, min, &node.value)
  right := tree.blackHeight(node.right, &node.value, max)

  if left < 0 || left != right {
    return -1
  }

  if !node.isRed {
    left++
  }

  return left
}

func (tree *RedBlackTree) Valid() bool {
  return !tree.isRed(tree.root) && tree.blackHeight(tree.root, nil, nil) > 0
}

func (tree *RedBlackTree) appendSubtree(node *treeNode, result *string) {
  if node == nil {
    return
  }

  color := "B"

  if node.isRed {
    color = "R"
  }

  *result += fmt.Sprintf("%d(%s) ", node.value, color)
  tree.appendSubtree(node.left, result)
  tree.appendSubtree(node.right, result)
}

func (tree *RedBlackTree) ToString() string {
  result := ""
  tree.appendSubtree(tree.root, &result)

  return result + "\n"
}

func (tree *RedBlackTree) Print() {
  fmt.Print(tree.ToString())
}
