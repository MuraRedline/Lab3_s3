package twolist

import (
	"fmt"
	"strings"
)

type NodeT struct {
	number string
	next   *NodeT
	prev   *NodeT
}

type TwoList struct {
	head *NodeT
	tail *NodeT
}

func AddToEndTwo(lists *TwoList, element string) {
	newNode := &NodeT{number: element, next: nil, prev: lists.tail}
	if lists.head != nil {
		lists.tail.next = newNode
		lists.tail = newNode
	} else {
		lists.head = newNode
		lists.tail = newNode
	}
}

func AddToHeadTwo(lists *TwoList, element string) {
	newNode := &NodeT{number: element, next: lists.head, prev: nil}
	if lists.head != nil {
		lists.head.prev = newNode
		lists.head = newNode
	} else {
		lists.head = newNode
		lists.tail = newNode
	}
}

func findNode(list *TwoList, target string) *NodeT {
	for node := list.head; node != nil; node = node.next {
		if node.number == target {
			return node
		}
	}
	return nil
}

func InsertBefore(list *TwoList, target, element string) bool {
	current := findNode(list, target)
	if current == nil {
		return false
	}
	item := &NodeT{number: element, prev: current.prev, next: current}
	if current.prev == nil {
		list.head = item
	} else {
		current.prev.next = item
	}
	current.prev = item
	return true
}

func InsertAfter(list *TwoList, target, element string) bool {
	current := findNode(list, target)
	if current == nil {
		return false
	}
	item := &NodeT{number: element, prev: current, next: current.next}
	if current.next == nil {
		list.tail = item
	} else {
		current.next.prev = item
	}
	current.next = item
	return true
}

func DeleteBefore(list *TwoList, target string) bool {
	current := findNode(list, target)
	if current == nil || current.prev == nil {
		return false
	}
	unlink(list, current.prev)
	return true
}

func DeleteAfter(list *TwoList, target string) bool {
	current := findNode(list, target)
	if current == nil || current.next == nil {
		return false
	}
	unlink(list, current.next)
	return true
}

func unlink(list *TwoList, node *NodeT) {
	if node.prev == nil {
		list.head = node.next
	} else {
		node.prev.next = node.next
	}
	if node.next == nil {
		list.tail = node.prev
	} else {
		node.next.prev = node.prev
	}
	node.prev = nil
	node.next = nil
}

func DeleteToHeadTwo(list *TwoList) {
	if list != nil && list.head != nil {
		unlink(list, list.head)
	}
}

func DeleteToEndTwo(list *TwoList) {
	if list != nil && list.tail != nil {
		unlink(list, list.tail)
	}
}

func DeleteValueTwo(list *TwoList, element string) {
	if node := findNode(list, element); node != nil {
		unlink(list, node)
	}
}

func QuestTwo(ptr *TwoList, element string) {
	newNode := ptr.head
	for newNode != nil {
		if newNode.number == element {
			fmt.Println("Found")
			return
		}
		newNode = newNode.next
	}
	fmt.Println("ошибка")
}

func PrintNodeTwo(ptr *TwoList) {
	newNode := ptr.head
	if newNode == nil {
		fmt.Println("ошиббка лист пустой")
		return
	}
	fmt.Println("List:")
	for newNode != nil {
		fmt.Println(newNode.number)
		newNode = newNode.next
	}
}

func WorkTwoList(comand string, list *TwoList) {
	parts := strings.Fields(comand)
	if len(parts) < 2 {
		return
	}
	switch parts[1] {
	case "DPUSHHEAD", "DPUSH":
		if len(parts) < 3 {
			return
		}
		AddToHeadTwo(list, parts[2])
	case "DPUSHEND", "DAPPEND":
		if len(parts) < 3 {
			return
		}
		AddToEndTwo(list, parts[2])
	case "DPOPHEAD", "DDELHEAD":
		DeleteToHeadTwo(list)
	case "DRETURN", "DGET":
		if len(parts) < 3 {
			return
		}
		QuestTwo(list, parts[2])
	case "DPOPEND", "DDELEND":
		DeleteToEndTwo(list)
	case "DPOPV", "DREMOVE":
		if len(parts) < 3 {
			return
		}
		DeleteValueTwo(list, parts[2])
	case "DBEFORE":
		if len(parts) < 4 {
			return
		}
		if !InsertBefore(list, parts[2], parts[3]) {
			fmt.Println("Указанный узел или его сосед отсутствует.")
		}
	case "DAFTER":
		if len(parts) < 4 {
			return
		}
		if !InsertAfter(list, parts[2], parts[3]) {
			fmt.Println("Указанный узел или его сосед отсутствует.")
		}
	case "DDELBEFORE":
		if len(parts) < 3 {
			return
		}
		if !DeleteBefore(list, parts[2]) {
			fmt.Println("Указанный узел или его сосед отсутствует.")
		}
	case "DDELAFTER":
		if len(parts) < 3 {
			return
		}
		if !DeleteAfter(list, parts[2]) {
			fmt.Println("Указанный узел или его сосед отсутствует.")
		}
	case "PRINT":
		PrintNodeTwo(list)
	}
}
