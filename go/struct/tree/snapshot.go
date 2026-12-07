package tree

type State struct {
	Value int    `json:"value"`
	Left  *State `json:"left"`
	Right *State `json:"right"`
}

func (t *Tree) Snapshot() *State {
	if t == nil {
		return nil
	}
	return &State{Value: t.value, Left: t.left.Snapshot(), Right: t.right.Snapshot()}
}

func Restore(state *State) *Tree {
	if state == nil {
		return nil
	}
	return &Tree{value: state.Value, left: Restore(state.Left), right: Restore(state.Right)}
}
