package tree

import (
	"github.com/stretchr/testify/require"
	"testing"
)

func TestTreeCommands(t *testing.T) {
	var root *Tree
	for _, command := range []string{"T", "T TPUSH", "T TREMOVE", "T TPUSH bad", "T TREMOVE bad", "T TPUSH 10", "T TPUSH 15", "T TCHECK"} {
		WorkTree(command, &root)
	}
	require.False(t, checkComplete(root, 0, countNumNodes(root)))
	WorkTree("T TPUSH 5", &root)
	for _, command := range []string{"T TCHECK", "T PRINT", "T TSEARCH 5", "T TSEARCH 20"} {
		WorkTree(command, &root)
	}
	require.True(t, checkComplete(root, 0, countNumNodes(root)))
	require.Equal(t, 3, countNumNodes(root))
	require.Equal(t, &State{Value: 10, Left: &State{Value: 5}, Right: &State{Value: 15}}, root.Snapshot())
	require.Equal(t, root, Restore(root.Snapshot()))
}
func BenchmarkTreeInsertThree(b *testing.B) {
	for i := 0; i < b.N; i++ {
		var root *Tree
		AddTree(&root, 10)
		AddTree(&root, 5)
		AddTree(&root, 15)
	}
}

func TestTreeRemove(t *testing.T) {
	var root *Tree
	for _, cmd := range []string{"T TADD 10", "T TADD 5", "T TADD 7", "T TADD 15", "T TADD 14", "T TADD 6", "T TADD 15"} {
		WorkTree(cmd, &root)
	}
	require.True(t, searchTree(root, 7))
	require.True(t, searchTree(root, 14))

	WorkTree("T TREMOVE 99", &root)
	require.Equal(t, 7, countNumNodes(root))
	WorkTree("T TREMOVE 10", &root) // Корень с двумя потомками.
	require.Equal(t, 7, root.value)
	require.False(t, searchTree(root, 10))
	require.True(t, searchTree(root, 6))

	WorkTree("T TREMOVE 15", &root) // Из двух одинаковых значений удаляется одно.
	require.True(t, searchTree(root, 15))
	require.Equal(t, 5, countNumNodes(root))

	for _, value := range []int{15, 5, 6, 14, 7} {
		var removed bool
		root, removed = removeTree(root, value)
		require.True(t, removed)
	}
	require.Nil(t, root)
}
