package snapshot

import (
	"bytes"
	"encoding/gob"
	"os"
	"path/filepath"
	"testing"

	"project/struct/array"
	"project/struct/hashtab"
	"project/struct/list"
	"project/struct/queue"
	"project/struct/stack"
	"project/struct/twolist"

	"github.com/stretchr/testify/require"
)

func TestLoadDamagedFile(t *testing.T) {
	path := filepath.Join(t.TempDir(), "state.json")
	for _, data := range []string{"{", "{}", `{"version":1}`, `{"version":1,"array":{"capacity":1}}`, `{"version":1} {}`} {
		require.NoError(t, os.WriteFile(path, []byte(data), 0600))
		_, err := Load(path)
		require.Error(t, err)
	}
}

func TestBinarySnapshot(t *testing.T) {
	path := filepath.Join(t.TempDir(), "list.bin")
	project := Project{
		Array: array.NewArr(3), Hash: hashtab.NewHashTab(5),
		Stack: &stack.Stack{}, Queue: &queue.Queue{}, List: &list.List{},
		DoubleList: twolist.FromValues([]string{"first", "second"}),
	}
	require.NoError(t, project.Save(path))

	raw, err := os.ReadFile(path)
	require.NoError(t, err)
	var state State
	require.NoError(t, gob.NewDecoder(bytes.NewReader(raw)).Decode(&state))
	require.Equal(t, []string{"first", "second"}, state.DoubleList)

	loaded, err := Load(path)
	require.NoError(t, err)
	require.Nil(t, loaded.Tree)
	twolist.DeleteToEndTwo(loaded.DoubleList)
	require.Equal(t, []string{"first"}, loaded.DoubleList.Values())
}

func TestLoadDamagedBinaryFile(t *testing.T) {
	path := filepath.Join(t.TempDir(), "state.bin")
	var valid bytes.Buffer
	encoder := gob.NewEncoder(&valid)
	state := State{Version: 1, Array: array.NewArr(1).Snapshot(), Hash: hashtab.NewHashTab(1).Snapshot()}
	require.NoError(t, encoder.Encode(state))
	truncated := append([]byte(nil), valid.Bytes()[:valid.Len()-1]...)
	require.NoError(t, encoder.Encode(state)) // В файле должен быть ровно один снимок.

	for _, data := range [][]byte{truncated, valid.Bytes(), []byte(`{"version":1}`)} {
		require.NoError(t, os.WriteFile(path, data, 0600))
		_, err := Load(path)
		require.Error(t, err)
	}
}
