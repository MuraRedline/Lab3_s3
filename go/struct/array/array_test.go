package array

import (
	"github.com/stretchr/testify/require"
	"testing"
)

func TestArrayCommands(t *testing.T) {
	a := NewArr(1)
	for _, command := range []string{"M", "M MPUSH", "M MADDINDEX", "M MREMOVE", "M MREPLACE", "M MRETURN", "M MADDINDEX x bad", "M MREMOVE bad", "M MREPLACE x bad", "M MRETURN bad", "M MADDINDEX x -1", "M MREMOVE 0", "M MREPLACE x 0", "M MRETURN 0"} {
		WorkMasiv(command, a)
	}
	require.Zero(t, a.Size())
	WorkMasiv("M MPUSH b", a)
	WorkMasiv("M MADDINDEX a 0", a)
	WorkMasiv("M MPUSH c", a)
	WorkMasiv("M MRETURN 1", a)
	WorkMasiv("M MREPLACE B 1", a)
	WorkMasiv("M MREMOVE 0", a)
	WorkMasiv("M MSIZE", a)
	WorkMasiv("M PRINT", a)
	require.Equal(t, []string{"B", "c"}, a.Snapshot().Values)
	restored, err := Restore(a.Snapshot())
	require.NoError(t, err)
	require.Equal(t, a.Snapshot(), restored.Snapshot())
	_, err = Restore(State{})
	require.Error(t, err)
}
func BenchmarkArrayAppendRemove(b *testing.B) {
	a := NewArr(1)
	for i := 0; i < b.N; i++ {
		a.AddArr("a")
		a.removeItemByIndex(0)
	}
}
