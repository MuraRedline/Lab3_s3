package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"

	"project/struct/array"
	"project/struct/hashtab"
	"project/struct/list"
	"project/struct/queue"
	"project/struct/snapshot"
	"project/struct/stack"
	"project/struct/tree"
	"project/struct/twolist"
)

func main() {
	fmt.Println("старт программы")

	arr := array.NewArr(5)
	var root *tree.Tree
	myStack := &stack.Stack{}
	newQueue := &queue.Queue{}
	lists := &list.List{}
	listss := &twolist.TwoList{}
	ht := hashtab.NewHashTab(5)

	scanner := bufio.NewScanner(os.Stdin)
	for {
		fmt.Print(" ")
		if !scanner.Scan() {
			break
		}
		comand := strings.TrimSpace(scanner.Text())
		parts := strings.Fields(comand)
		if len(parts) == 0 {
			continue
		}

		switch parts[0] {
		case "M":
			array.WorkMasiv(comand, arr)
		case "T":
			tree.WorkTree(comand, &root)
		case "S":
			stack.WorkStack(comand, myStack)
		case "Q":
			queue.WorkQueue(comand, newQueue)
		case "L":
			list.WorkList(comand, lists)
		case "D":
			twolist.WorkTwoList(comand, listss)
		case "H":
			hashtab.WorkHash(comand, ht)
		case "SAVE", "LOAD":
			path := strings.Trim(strings.TrimSpace(strings.TrimPrefix(comand, parts[0])), "\"")
			if path == "" {
				fmt.Println("Укажите имя файла.")
				continue
			}
			if parts[0] == "SAVE" {
				state := snapshot.Project{Array: arr, Tree: root, Stack: myStack, Queue: newQueue, List: lists, DoubleList: listss, Hash: ht}
				if err := state.Save(path); err != nil {
					fmt.Println("Не удалось сохранить состояние:", err)
				} else {
					fmt.Println("Состояние сохранено.")
				}
			} else {
				state, err := snapshot.Load(path)
				if err != nil {
					fmt.Println("Не удалось загрузить состояние:", err)
				} else {
					arr, root, myStack, newQueue = state.Array, state.Tree, state.Stack, state.Queue
					lists, listss, ht = state.List, state.DoubleList, state.Hash
					fmt.Println("Состояние загружено.")
				}
			}
		case "EXIT":
			return
		default:
			fmt.Println("оишбка")
		}
	}
}
