package snapshot

import (
	"encoding/gob"
	"encoding/json"
	"errors"
	"io"
	"os"
	"path/filepath"

	"project/struct/array"
	"project/struct/hashtab"
	"project/struct/list"
	"project/struct/queue"
	"project/struct/stack"
	"project/struct/tree"
	"project/struct/twolist"
)

type State struct {
	Version    int           `json:"version"`
	Array      array.State   `json:"array"`
	Tree       *tree.State   `json:"tree"`
	Stack      []string      `json:"stack"`
	Queue      []string      `json:"queue"`
	List       []string      `json:"list"`
	DoubleList []string      `json:"double_list"`
	Hash       hashtab.State `json:"hash"`
}

type Project struct {
	Array      *array.Arr
	Tree       *tree.Tree
	Stack      *stack.Stack
	Queue      *queue.Queue
	List       *list.List
	DoubleList *twolist.TwoList
	Hash       *hashtab.HashTab
}

func (p Project) Save(path string) error {
	file, err := os.CreateTemp(filepath.Dir(path), ".lr3-*.tmp")
	if err != nil {
		return err
	}
	defer os.Remove(file.Name())

	data := State{
		Version: 1, Array: p.Array.Snapshot(), Tree: p.Tree.Snapshot(),
		Stack: p.Stack.Values(), Queue: p.Queue.Values(), List: p.List.Values(),
		DoubleList: p.DoubleList.Values(), Hash: p.Hash.Snapshot(),
	}
	if filepath.Ext(path) == ".bin" {
		err = gob.NewEncoder(file).Encode(data)
	} else {
		encoder := json.NewEncoder(file)
		encoder.SetIndent("", "  ")
		err = encoder.Encode(data)
	}
	closeErr := file.Close()
	if err != nil {
		return err
	}
	if closeErr != nil {
		return closeErr
	}
	return os.Rename(file.Name(), path)
}

func Load(path string) (Project, error) {
	file, err := os.Open(path)
	if err != nil {
		return Project{}, err
	}
	defer file.Close()

	var data State
	var decode func(any) error
	if filepath.Ext(path) == ".bin" {
		decode = gob.NewDecoder(file).Decode
	} else {
		decode = json.NewDecoder(file).Decode
	}
	if err = decode(&data); err != nil {
		return Project{}, err
	}
	if decode(new(any)) != io.EOF || data.Version != 1 {
		return Project{}, errors.New("неверный формат файла")
	}
	a, err := array.Restore(data.Array)
	if err != nil {
		return Project{}, err
	}
	h, err := hashtab.Restore(data.Hash)
	if err != nil {
		return Project{}, err
	}
	return Project{
		Array: a, Tree: tree.Restore(data.Tree), Stack: stack.FromValues(data.Stack),
		Queue: queue.FromValues(data.Queue), List: list.FromValues(data.List),
		DoubleList: twolist.FromValues(data.DoubleList), Hash: h,
	}, nil
}
