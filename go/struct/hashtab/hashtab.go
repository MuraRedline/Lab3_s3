package hashtab

import (
	"fmt"
	"hash/fnv"
	"strings"
)

type Item struct {
	key   string
	value string
	next  *Item
}

type HashTab struct {
	sizeArr int
	tabl    []*Item
}

func NewHashTab(size int) *HashTab {
	return &HashTab{
		sizeArr: size,
		tabl:    make([]*Item, size),
	}
}

func (ht *HashTab) Hash(itemKey string) int {
	h := fnv.New32a()
	h.Write([]byte(itemKey))
	return int(h.Sum32()) % ht.sizeArr
}

func (ht *HashTab) find(key string) *Item {
	for item := ht.tabl[ht.Hash(key)]; item != nil; item = item.next {
		if item.key == key {
			return item
		}
	}
	return nil
}

func (ht *HashTab) insert(key, value string) {
	index := ht.Hash(key)
	ht.tabl[index] = &Item{key: key, value: value, next: ht.tabl[index]}
}

func (ht *HashTab) AddHash(key, value string) {
	if ht.find(key) != nil {
		fmt.Printf(" ключ '%s' уже существует. значение не добавлено.\n", key)
		return
	}
	ht.insert(key, value)
}

func (ht *HashTab) SetHash(key, value string) {
	if item := ht.find(key); item != nil {
		item.value = value
		return
	}
	ht.insert(key, value)
}

func (ht *HashTab) KeyItem(key string) {
	if item := ht.find(key); item != nil {
		fmt.Printf("ключ: %s значение: %s\n", key, item.value)
		return
	}
	fmt.Println("такого ключа нет.")
}

func (ht *HashTab) DelValue(key string) {
	index := ht.Hash(key)
	var previous *Item
	for item := ht.tabl[index]; item != nil; item = item.next {
		if item.key == key {
			if previous == nil {
				ht.tabl[index] = item.next
			} else {
				previous.next = item.next
			}
			return
		}
		previous = item
	}
	fmt.Println("такого ключа нет.")
}

func (ht *HashTab) Print() {
	for _, first := range ht.tabl {
		for item := first; item != nil; item = item.next {
			fmt.Printf("ключ: %s занчение: %s\n", item.key, item.value)
		}
	}
}

func WorkHash(comand string, ht *HashTab) {
	parts := strings.Fields(comand)
	if len(parts) < 2 {
		return
	}
	switch parts[1] {
	case "HPUSH":
		if len(parts) < 4 {
			return
		}
		ht.AddHash(parts[2], parts[3])
	case "HSET":
		if len(parts) < 4 {
			return
		}
		ht.SetHash(parts[2], parts[3])
	case "HRETURNVAL", "HGET":
		if len(parts) < 3 {
			return
		}
		ht.KeyItem(parts[2])
	case "HPOP", "HDEL":
		if len(parts) < 3 {
			return
		}
		ht.DelValue(parts[2])
	case "PRINT":
		ht.Print()
	}
}
