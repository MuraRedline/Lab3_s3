package queue

// Values возвращает элементы в порядке обхода от головы.
func (s *Queue) Values() []string {
	values := []string{}
	for node := s.head; node != nil; node = node.next {
		values = append(values, node.person)
	}
	return values
}

func FromValues(values []string) *Queue {
	result := &Queue{}
	for _, value := range values {
		pushQ(result, value)
	}
	return result
}
