package stack

import (
	"github.com/stretchr/testify/require"
	"testing"
)

func TestStackOrder(t *testing.T) {
	data := &Stack{}
	WorkStack("S", data)
	WorkStack("S SPUSH", data)
	WorkStack("S SPOP", data)
	WorkStack("S SPUSH a", data)
	WorkStack("S SPUSH b", data)
	WorkStack("S PRINT", data)
	WorkStack("S SPOP", data)
	require.Equal(t, []string{"a"}, data.Values())
	WorkStack("S SPOP", data)
	require.Empty(t, data.Values())
	restored := FromValues([]string{"one", "two"})
	require.Equal(t, []string{"one", "two"}, restored.Values())
}

func BenchmarkStackPushPop(b *testing.B) {
	data := &Stack{}
	for i := 0; i < b.N; i++ {
		push(data, "one")
		pop(data)
	}
}
