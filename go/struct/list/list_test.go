package list

import (
	"github.com/stretchr/testify/require"
	"testing"
)

func TestListCommands(t *testing.T) {
	data := &List{}
	WorkList("L", data)
	WorkList("L LPUSHHEAD", data)
	WorkList("L LPUSHEND", data)
	WorkList("L LPOPV", data)
	WorkList("L LRETURN", data)
	WorkList("L PRINT", data)
	WorkList("L LPOPHEAD", data)
	WorkList("L LPOPEND", data)
	WorkList("L LPUSHEND b", data)
	WorkList("L LPUSHHEAD a", data)
	WorkList("L LPUSHEND c", data)
	WorkList("L LPUSHEND d", data)
	WorkList("L LRETURN d", data)
	WorkList("L LRETURN missing", data)
	WorkList("L PRINT", data)
	require.Equal(t, []string{"a", "b", "c", "d"}, data.Values())
	WorkList("L LPOPV missing", data)
	WorkList("L LPOPV b", data)
	WorkList("L LPOPEND", data)
	WorkList("L LPOPV a", data)
	require.Equal(t, []string{"c"}, data.Values())
	WorkList("L LPOPEND", data)
	WorkList("L LPUSHHEAD x", data)
	WorkList("L LPUSHHEAD y", data)
	WorkList("L LPOPHEAD", data)
	WorkList("L LPOPV x", data)
	require.Empty(t, data.Values())
	require.Equal(t, []string{"a", "b"}, FromValues([]string{"a", "b"}).Values())
}
func BenchmarkListInsertDeleteHead(b *testing.B) {
	data := &List{}
	for i := 0; i < b.N; i++ {
		AddToHead(data, "one")
		DeleteToHead(data)
	}
}

func TestNeighbors(t *testing.T) {
	list := &List{}
	for _, command := range []string{
		"L LBEFORE", "L LAFTER", "L LDELBEFORE", "L LDELAFTER",
		"L LBEFORE missing x", "L LAFTER missing x", "L LDELBEFORE missing", "L LDELAFTER missing",
	} {
		WorkList(command, list)
	}
	require.Empty(t, list.Values())

	WorkList("L LPUSH b", list)
	WorkList("L LBEFORE b a", list)
	WorkList("L LAFTER b d", list)
	WorkList("L LBEFORE d c", list)
	WorkList("L LAFTER b x", list)
	require.Equal(t, []string{"a", "b", "x", "c", "d"}, list.Values())

	WorkList("L LDELBEFORE a", list)
	WorkList("L LDELAFTER d", list)
	require.Equal(t, []string{"a", "b", "x", "c", "d"}, list.Values())

	WorkList("L LDELBEFORE c", list) // Удаляем x из середины.
	WorkList("L LDELBEFORE b", list) // Удаляем голову a.
	WorkList("L LDELAFTER c", list)  // Удаляем хвост d.
	require.Equal(t, []string{"b", "c"}, list.Values())

	WorkList("L LDELAFTER b", list)
	WorkList("L LDELHEAD", list)
	require.Empty(t, list.Values())

}

func TestDeleteBeforeWithDuplicateValues(t *testing.T) {
	list := FromValues([]string{"x", "a", "x", "target"})
	require.True(t, DeleteBefore(list, "target"))
	require.Equal(t, []string{"x", "a", "target"}, list.Values())
}
