package stack

// Values возвращает элементы в порядке обхода от головы.
func (s *Stack) Values() []string {
	values := []string{}
	for node := s.head; node != nil; node = node.next {
		values = append(values, node.person)
	}
	return values
}

func FromValues(values []string) *Stack {
	result := &Stack{}
	for i := len(values) - 1; i >= 0; i-- {
		push(result, values[i])
	}
	return result
}
