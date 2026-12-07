package list

import (
	"fmt"
	"strings"
)

type Node struct {
	number string
	next   *Node
}

type List struct {
	head *Node
}

func AddToHead(ptr *List, element string) {
	newNode := &Node{number: element, next: ptr.head}
	ptr.head = newNode
}

func AddToEnd(ptr *List, element string) {
	newNode := &Node{number: element, next: nil}
	if ptr.head == nil {
		ptr.head = newNode
	} else {
		nextNode := ptr.head
		for nextNode.next != nil {
			nextNode = nextNode.next
		}
		nextNode.next = newNode
	}
}

func DeleteToHead(node *List) {
	if node.head != nil {
		deleteNode := node.head
		node.head = deleteNode.next
		deleteNode.next = nil
	}
}

func DeleteToEnd(node *List) {
	if node.head != nil {
		if node.head.next == nil {
			node.head = nil
		} else {
			deleteNode := node.head
			for deleteNode.next.next != nil {
				deleteNode = deleteNode.next
			}
			deleteNode.next = nil
		}
	}
}

// findNode возвращает первый подходящий узел и узел перед ним.
func findNode(list *List, target string) (current, previous *Node) {
	current = list.head
	for current != nil && current.number != target {
		previous = current
		current = current.next
	}
	return current, previous
}

func InsertBefore(list *List, target, element string) bool {
	current, previous := findNode(list, target)
	if current == nil {
		return false
	}
	item := &Node{number: element, next: current}
	if previous == nil {
		list.head = item
	} else {
		previous.next = item
	}
	return true
}

func InsertAfter(list *List, target, element string) bool {
	current, _ := findNode(list, target)
	if current == nil {
		return false
	}
	current.next = &Node{number: element, next: current.next}
	return true
}

func DeleteBefore(list *List, target string) bool {
	var previous, beforePrevious *Node
	for current := list.head; current != nil; current = current.next {
		if current.number == target {
			if previous == nil {
				return false
			}
			unlink(list, previous, beforePrevious)
			return true
		}
		beforePrevious = previous
		previous = current
	}
	return false
}

func DeleteAfter(list *List, target string) bool {
	current, _ := findNode(list, target)
	if current == nil || current.next == nil {
		return false
	}
	deleted := current.next
	current.next = deleted.next
	deleted.next = nil
	return true
}

func DeleteValue(list *List, element string) {
	current, previous := findNode(list, element)
	if current == nil {
		fmt.Println("ошибка")
		return
	}
	unlink(list, current, previous)
}

func unlink(list *List, current, previous *Node) {
	if previous == nil {
		list.head = current.next
	} else {
		previous.next = current.next
	}
	current.next = nil
}

func Quest(ptr *List, element string) {
	newNode := ptr.head
	for newNode != nil {
		if newNode.number == element {
			fmt.Println("найдено")
			return
		}
		newNode = newNode.next
	}
	fmt.Println("ошибка")
}

func PrintNode(ptr *List) {
	newNode := ptr.head
	if newNode == nil {
		fmt.Println("ошибка лситт пустой")
		return
	}
	fmt.Println("Лист:")
	for newNode != nil {
		fmt.Println(newNode.number)
		newNode = newNode.next
	}
}

func WorkList(comand string, list *List) {
	parts := strings.Fields(comand)
	if len(parts) < 2 {
		return
	}
	switch parts[1] {
	case "LPUSHHEAD", "LPUSH":
		if len(parts) < 3 {
			return
		}
		AddToHead(list, parts[2])
	case "LPUSHEND", "LAPPEND":
		if len(parts) < 3 {
			return
		}
		AddToEnd(list, parts[2])
	case "LPOPHEAD", "LDELHEAD":
		DeleteToHead(list)
	case "LRETURN", "LGET":
		if len(parts) < 3 {
			return
		}
		Quest(list, parts[2])
	case "LPOPEND", "LDELEND":
		DeleteToEnd(list)
	case "LPOPV", "LREMOVE":
		if len(parts) < 3 {
			return
		}
		DeleteValue(list, parts[2])
	case "LBEFORE":
		if len(parts) < 4 {
			return
		}
		if !InsertBefore(list, parts[2], parts[3]) {
			fmt.Println("Указанный узел или его сосед отсутствует.")
		}
	case "LAFTER":
		if len(parts) < 4 {
			return
		}
		if !InsertAfter(list, parts[2], parts[3]) {
			fmt.Println("Указанный узел или его сосед отсутствует.")
		}
	case "LDELBEFORE":
		if len(parts) < 3 {
			return
		}
		if !DeleteBefore(list, parts[2]) {
			fmt.Println("Указанный узел или его сосед отсутствует.")
		}
	case "LDELAFTER":
		if len(parts) < 3 {
			return
		}
		if !DeleteAfter(list, parts[2]) {
			fmt.Println("Указанный узел или его сосед отсутствует.")
		}
	case "PRINT":
		PrintNode(list)
	}
}
