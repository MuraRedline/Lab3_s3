package tree

import (
	"fmt"
	"strconv"
	"strings"
)

type Tree struct {
	value int
	left  *Tree
	right *Tree
}

func AddTree(root **Tree, value int) {
	if *root == nil {
		*root = &Tree{value: value, left: nil, right: nil}
		return
	}
	if value <= (*root).value {
		AddTree(&(*root).left, value)
	} else {
		AddTree(&(*root).right, value)
	}
}

func searchTree(root *Tree, value int) bool {
	for root != nil {
		if root.value == value {
			return true
		}
		if value < root.value {
			root = root.left
		} else {
			root = root.right
		}
	}
	return false
}

func removeTree(root *Tree, value int) (*Tree, bool) {
	if root == nil {
		return nil, false
	}
	var removed bool
	if value < root.value {
		root.left, removed = removeTree(root.left, value)
		return root, removed
	}
	if value > root.value {
		root.right, removed = removeTree(root.right, value)
		return root, removed
	}
	if root.left == nil {
		return root.right, true
	}
	if root.right == nil {
		return root.left, true
	}

	// Находим наибольшее значение слева, чтобы сохранить порядок дерева.
	previous := root.left
	for previous.right != nil {
		previous = previous.right
	}
	root.value = previous.value
	root.left, _ = removeTree(root.left, previous.value)
	return root, true
}

func printTree(root *Tree, level int) {
	if root != nil {
		printTree(root.left, level+1)
		for i := 0; i < level; i++ {
			fmt.Print("   ")
		}
		fmt.Println(root.value)
		printTree(root.right, level+1)
	}
}

func countNumNodes(tree *Tree) int {
	if tree == nil {
		return 0
	}
	return 1 + countNumNodes(tree.left) + countNumNodes(tree.right)
}

func checkComplete(tree *Tree, index int, numberNodes int) bool {
	if tree == nil {
		return true
	}
	if index >= numberNodes {
		return false
	}
	return checkComplete(tree.left, 2*index+1, numberNodes) && checkComplete(tree.right, 2*index+2, numberNodes)
}

func WorkTree(comand string, root **Tree) {
	parts := strings.Fields(comand)
	if len(parts) < 2 {
		return
	}
	switch parts[1] {
	case "TPUSH", "TADD":
		if len(parts) < 3 {
			return
		}
		value, err := strconv.Atoi(parts[2])
		if err != nil {
			return
		}
		AddTree(root, value)
	case "TSEARCH", "TREMOVE":
		if len(parts) < 3 {
			return
		}
		value, err := strconv.Atoi(parts[2])
		if err != nil {
			return
		}
		if parts[1] == "TSEARCH" {
			if searchTree(*root, value) {
				fmt.Println("есть элемент")
			} else {
				fmt.Println("такого элемента нету")
			}
			return
		}
		var removed bool
		*root, removed = removeTree(*root, value)
		if removed {
			fmt.Println("Элемент удалён.")
		} else {
			fmt.Println("такого элемента нету")
		}
	case "TCHECK", "TCOMPLETE":
		nodeCount := countNumNodes(*root)
		index := 0
		if checkComplete(*root, index, nodeCount) {
			fmt.Println("это бинарное дерево")
		} else {
			fmt.Println("это не бинарное дерево")
		}
	case "PRINT":
		printTree(*root, 0)
	}
}
