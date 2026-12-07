package twolist

import (
	"github.com/stretchr/testify/require"
	"testing"
)

func TestTwoListCommands(t *testing.T) {
	data := &TwoList{}
	WorkTwoList("D", data)
	WorkTwoList("D DPUSHHEAD", data)
	WorkTwoList("D DPUSHEND", data)
	WorkTwoList("D DPOPV", data)
	WorkTwoList("D DRETURN", data)
	WorkTwoList("D PRINT", data)
	WorkTwoList("D DPOPHEAD", data)
	WorkTwoList("D DPOPEND", data)
	WorkTwoList("D DPUSHEND b", data)
	WorkTwoList("D DPUSHHEAD a", data)
	WorkTwoList("D DPUSHEND c", data)
	WorkTwoList("D DPUSHEND d", data)
	WorkTwoList("D DRETURN d", data)
	WorkTwoList("D DRETURN missing", data)
	WorkTwoList("D PRINT", data)
	require.Equal(t, []string{"a", "b", "c", "d"}, data.Values())
	WorkTwoList("D DPOPV missing", data)
	WorkTwoList("D DPOPV b", data)
	WorkTwoList("D DPOPEND", data)
	WorkTwoList("D DPOPV a", data)
	require.Equal(t, []string{"c"}, data.Values())
	WorkTwoList("D DPOPEND", data)
	WorkTwoList("D DPUSHHEAD x", data)
	WorkTwoList("D DPUSHHEAD y", data)
	WorkTwoList("D DPOPHEAD", data)
	WorkTwoList("D DPOPV x", data)
	require.Empty(t, data.Values())
	require.Equal(t, []string{"a", "b"}, FromValues([]string{"a", "b"}).Values())
}
func BenchmarkTwoListInsertDeleteHead(b *testing.B) {
	data := &TwoList{}
	for i := 0; i < b.N; i++ {
		AddToHeadTwo(data, "one")
		DeleteToHeadTwo(data)
	}
}

func TestNeighbors(t *testing.T) {
	list := &TwoList{}
	for _, command := range []string{
		"D DBEFORE", "D DAFTER", "D DDELBEFORE", "D DDELAFTER",
		"D DBEFORE missing x", "D DAFTER missing x", "D DDELBEFORE missing", "D DDELAFTER missing",
	} {
		WorkTwoList(command, list)
	}
	require.Empty(t, list.Values())

	WorkTwoList("D DPUSH b", list)
	WorkTwoList("D DBEFORE b a", list)
	WorkTwoList("D DAFTER b d", list)
	WorkTwoList("D DBEFORE d c", list)
	WorkTwoList("D DAFTER b x", list)
	require.Equal(t, []string{"a", "b", "x", "c", "d"}, list.Values())

	WorkTwoList("D DDELBEFORE a", list)
	WorkTwoList("D DDELAFTER d", list)
	require.Equal(t, []string{"a", "b", "x", "c", "d"}, list.Values())

	WorkTwoList("D DDELBEFORE c", list) // Удаляем x из середины.
	WorkTwoList("D DDELBEFORE b", list) // Удаляем голову a.
	WorkTwoList("D DDELAFTER c", list)  // Удаляем хвост d.
	require.Equal(t, []string{"b", "c"}, list.Values())
	require.Same(t, list.head, list.tail.prev)
	require.Same(t, list.tail, list.head.next)
	require.Nil(t, list.head.prev)
	require.Nil(t, list.tail.next)
	WorkTwoList("D DDELAFTER b", list)
	WorkTwoList("D DDELHEAD", list)
	require.Empty(t, list.Values())
	require.Nil(t, list.head)
	require.Nil(t, list.tail)
}

func TestRemoveValueFromEmptyAndSingleNode(t *testing.T) {
	list := &TwoList{}
	WorkTwoList("D DPOPV missing", list)
	require.Nil(t, list.head)
	require.Nil(t, list.tail)
	WorkTwoList("D DAPPEND only", list)
	WorkTwoList("D DREMOVE only", list)
	require.Nil(t, list.head)
	require.Nil(t, list.tail)
	WorkTwoList("D DAPPEND new", list)
	require.Equal(t, []string{"new"}, list.Values())
	require.Same(t, list.head, list.tail)
}
