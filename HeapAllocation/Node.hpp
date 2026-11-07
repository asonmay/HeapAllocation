template <typename T>
struct Node
{
	T Value;
	Node* Previous;
	Node* Next;

	Node(T Value, Node* Previous, Node* Next);
};

template<typename T>
Node<T>::Node(T value, Node* previous, Node* next)
{
	Value = value;
	Previous = previous;
	Next = next;
}