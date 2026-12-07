package array

import "errors"

type State struct {
	Capacity int      `json:"capacity"`
	Values   []string `json:"values"`
}

func (a *Arr) Snapshot() State {
	return State{Capacity: a.capacity, Values: a.number[:a.sizes]}
}

func Restore(state State) (*Arr, error) {
	if state.Capacity < 1 || state.Capacity > 1000000 || len(state.Values) > state.Capacity {
		return nil, errors.New("неверный размер массива")
	}
	result := NewArr(state.Capacity)
	result.sizes = copy(result.number, state.Values)
	return result, nil
}
