package main

import (
	"github.com/stretchr/testify/require"
	"os"
	"path/filepath"
	"project/struct/hashtab"
	"project/struct/snapshot"
	"strings"
	"testing"
)

func TestConsoleSaveAndLoad(t *testing.T) {
	for _, format := range []string{"json", "bin"} {
		t.Run(format, func(t *testing.T) {
			checkConsoleSaveAndLoad(t, format)
		})
	}
}

func checkConsoleSaveAndLoad(t *testing.T, format string) {
	t.Helper()
	dir := t.TempDir()
	path := filepath.Join(dir, "state."+format)
	commands := strings.Join([]string{"", "unknown", "SAVE", "LOAD " + path, "M MPUSH alpha", "T TPUSH 10", "S SPUSH red", "Q QPUSH first", "Q QPUSH second", "L LPUSHEND green", "D DPUSHEND blue", "H HPUSH book one", "H HSET c one", "H HSET d two", "H HSET c changed",
		"H HGET c", "H HGET d", "H PRINT", "H HDEL d", "H HGET c",
		"L LAFTER green yellow", "D DBEFORE blue white",
		"M LENGTH", "M AGET 0", "S PRINT", "L PRINT", "D PRINT",
		"T TSEARCH 10", "T TSEARCH 99", "T TCOMPLETE", "SAVE " + path, "Q QPOP", "LOAD " + path, "Q PRINT", "EXIT"}, "\n")
	input, err := os.CreateTemp(dir, "input")
	require.NoError(t, err)
	defer input.Close()
	_, err = input.WriteString(commands)
	require.NoError(t, err)
	_, err = input.Seek(0, 0)
	require.NoError(t, err)
	output, err := os.CreateTemp(dir, "output")
	require.NoError(t, err)
	defer output.Close()
	oldIn, oldOut := os.Stdin, os.Stdout
	defer func() { os.Stdin, os.Stdout = oldIn, oldOut }()
	os.Stdin, os.Stdout = input, output
	main()
	raw, err := os.ReadFile(output.Name())
	require.NoError(t, err)
	for _, want := range []string{"Укажите имя файла.", "Не удалось загрузить состояние", "Состояние сохранено.", "Состояние загружено.", "first second", "ключ: c значение: changed", "ключ: d значение: two", "ключ: c занчение: changed", "ключ: d занчение: two", "Лист:\ngreen\nyellow", "List:\nwhite\nblue", "есть элемент", "такого элемента нету", "это бинарное дерево"} {
		require.Contains(t, string(raw), want)
	}
	restored, err := snapshot.Load(path)
	require.NoError(t, err)
	require.Equal(t, []string{"alpha"}, restored.Array.Snapshot().Values)
	require.Equal(t, 10, restored.Tree.Snapshot().Value)
	require.Equal(t, []string{"red"}, restored.Stack.Values())
	require.Equal(t, []string{"first", "second"}, restored.Queue.Values())
	require.Equal(t, []string{"green", "yellow"}, restored.List.Values())
	require.Equal(t, []string{"white", "blue"}, restored.DoubleList.Values())
	buckets := restored.Hash.Snapshot().Buckets
	require.Contains(t, buckets[restored.Hash.Hash("book")], hashtab.Pair{Key: "book", Value: "one"})
	require.Equal(t, []hashtab.Pair{{Key: "c", Value: "changed"}}, buckets[restored.Hash.Hash("c")])
}
