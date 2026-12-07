package hashtab

import (
	"github.com/stretchr/testify/require"
	"testing"
)

func TestHashCommands(t *testing.T) {
	h := NewHashTab(4)
	for _, cmd := range []string{"H", "H HPUSH", "H HRETURNVAL", "H HPOP", "H HPUSH book one", "H HPUSH book two", "H HRETURNVAL book", "H HRETURNVAL missing", "H PRINT"} {
		WorkHash(cmd, h)
	}
	require.Equal(t, []Pair{{Key: "book", Value: "one"}}, h.Snapshot().Buckets[h.Hash("book")])
	restored, err := Restore(h.Snapshot())
	require.NoError(t, err)
	require.Equal(t, h.Snapshot(), restored.Snapshot())
	WorkHash("H HPOP book", h)
	WorkHash("H HPOP book", h)
	require.Empty(t, h.Snapshot().Buckets[h.Hash("book")])
	_, err = Restore(State{})
	require.Error(t, err)
}
func BenchmarkHashInsertDelete(b *testing.B) {
	h := NewHashTab(10)
	for i := 0; i < b.N; i++ {
		h.AddHash("book", "one")
		h.DelValue("book")
	}
}

func TestHashCollision(t *testing.T) {
	table := NewHashTab(1) // Все ключи попадают в одну ячейку.
	WorkHash("H HSET c one", table)
	WorkHash("H HSET d two", table)
	WorkHash("H HPUSH c duplicate", table)
	WorkHash("H HSET c changed", table)
	require.Equal(t, []Pair{{Key: "d", Value: "two"}, {Key: "c", Value: "changed"}}, table.Snapshot().Buckets[0])

	restored, err := Restore(table.Snapshot())
	require.NoError(t, err)
	require.Equal(t, table.Snapshot(), restored.Snapshot())

	WorkHash("H HDEL d", table)
	require.Equal(t, []Pair{{Key: "c", Value: "changed"}}, table.Snapshot().Buckets[0])

	WorkHash("H HSET d two", table)
	WorkHash("H HDEL c", table)
	require.Equal(t, []Pair{{Key: "d", Value: "two"}}, table.Snapshot().Buckets[0])
	WorkHash("H HDEL d", table)
	require.Empty(t, table.Snapshot().Buckets[0])
}
