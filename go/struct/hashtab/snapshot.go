package hashtab

import "errors"

type Pair struct {
	Key   string `json:"key"`
	Value string `json:"value"`
}

type State struct {
	Buckets [][]Pair `json:"buckets"`
}

func (ht *HashTab) Snapshot() State {
	buckets := make([][]Pair, ht.sizeArr)
	for i, first := range ht.tabl {
		for node := first; node != nil; node = node.next {
			buckets[i] = append(buckets[i], Pair{Key: node.key, Value: node.value})
		}
	}
	return State{Buckets: buckets}
}

func Restore(state State) (*HashTab, error) {
	if len(state.Buckets) < 1 || len(state.Buckets) > 100000 {
		return nil, errors.New("неверный размер хеш-таблицы")
	}
	result := NewHashTab(len(state.Buckets))
	for i, bucket := range state.Buckets {
		for j := len(bucket) - 1; j >= 0; j-- {
			pair := bucket[j]
			if result.Hash(pair.Key) != i {
				return nil, errors.New("неверный индекс ключа")
			}
			result.tabl[i] = &Item{key: pair.Key, value: pair.Value, next: result.tabl[i]}
		}
	}
	return result, nil
}
