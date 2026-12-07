package queue

import (
	"github.com/stretchr/testify/require"
	"testing"
)

func TestQueueOrder(t *testing.T) {
	data := &Queue{}
	WorkQueue("Q", data)
	WorkQueue("Q QPUSH", data)
	WorkQueue("Q QPOP", data)
	WorkQueue("Q QPUSH a", data)
	WorkQueue("Q QPUSH b", data)
	WorkQueue("Q PRINT", data)
	WorkQueue("Q QPOP", data)
	require.Equal(t, []string{"b"}, data.Values())
	WorkQueue("Q QPOP", data)
	require.Empty(t, data.Values())
	restored := FromValues([]string{"one", "two"})
	require.Equal(t, []string{"one", "two"}, restored.Values())
}

func BenchmarkQueuePushPop(b *testing.B) {
	data := &Queue{}
	for i := 0; i < b.N; i++ {
		pushQ(data, "one")
		popQ(data)
	}
}
