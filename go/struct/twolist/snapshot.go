package twolist

// Values возвращает элементы в порядке обхода от головы.
func (s *TwoList) Values() []string {
	values := []string{}
	for node := s.head; node != nil; node = node.next {
		values = append(values, node.number)
	}
	return values
}

func FromValues(values []string) *TwoList {
	result := &TwoList{}
	for _, value := range values {
		AddToEndTwo(result, value)
	}
	return result
}
