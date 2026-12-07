package list

// Values возвращает элементы в порядке обхода от головы.
func (s *List) Values() []string {
	values := []string{}
	for node := s.head; node != nil; node = node.next {
		values = append(values, node.number)
	}
	return values
}

func FromValues(values []string) *List {
	result := &List{}
	var tail *Node
	for _, value := range values {
		item := &Node{number: value}
		if tail == nil {
			result.head = item
		} else {
			tail.next = item
		}
		tail = item
	}
	return result
}
