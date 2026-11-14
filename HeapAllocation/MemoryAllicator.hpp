#include <cstddef>
#include <cstdint>
#include <array>
#include <iostream>
#include <stdexcept>
#include "Node.hpp"

template <std::size_t Capacity>
class MemoryAllicator
{
public:
	std::array<std::uint8_t, Capacity> data;

	MemoryAllicator();
	void* Allocate(std::size_t size);
	void Free(void* ptr, std::size_t size);

private:
	const int startingPointerIndex = Capacity - (sizeof(std::size_t));

	template<typename T>
	void InsertPointer(T ptr, int destinationIndex);
	Node<std::size_t>** FindOpenSpace(std::size_t size);
};

template <std::size_t Capacity>
template <typename T>
void MemoryAllicator<Capacity>::InsertPointer(T ptr, int destinationIndex)
{
	uint8_t* bptr = &data[destinationIndex];
	T* destinationPtr = (T*)bptr;
	*destinationPtr = ptr;
}

template <std::size_t Capacity>
MemoryAllicator<Capacity>::MemoryAllicator()
{
	InsertPointer<uint8_t*>(data.data(), startingPointerIndex);
	Node<std::size_t> node = Node<std::size_t>(Capacity - sizeof(std::size_t), nullptr, nullptr);
	InsertPointer<Node<std::size_t>>(node, 0);
}

template <std::size_t Capacity>
Node<std::size_t>** MemoryAllicator<Capacity>::FindOpenSpace(std::size_t size)
{
	Node<std::size_t>** node = (Node<std::size_t>**)(&data[startingPointerIndex]);

	do
	{
		if ((*node)->Value > size)
		{
			return node;
		}
		else
		{
			node = &((*node)->Next);
		}
	} while ((*node)->Next != nullptr);

	return nullptr;
}

template <std::size_t Capacity>
void* MemoryAllicator<Capacity>::Allocate(std::size_t size)
{
	Node<std::size_t>** openSpace = FindOpenSpace(size);
	if (openSpace == nullptr)
	{
		throw std::runtime_error::runtime_error("No free space to allocate memory");
	}

	Node<std::size_t>* oldNode = *openSpace;
	Node<std::size_t>* newNode = new (((uint8_t*)(*openSpace)) + size) Node<std::size_t>(oldNode->Value - size, oldNode->Previous, oldNode->Next);
	*openSpace = newNode;
	if (newNode->Next != nullptr) newNode->Next->Previous = newNode;

	uint8_t* ptr = (uint8_t*)oldNode;
	while (ptr < (uint8_t*)*openSpace)
	{
		*ptr = 67;
		ptr++;
	}

	return (void*)oldNode;
}

template <std::size_t Capacity>
void MemoryAllicator<Capacity>::Free(void* ptr, std::size_t size)
{
	Node<std::size_t>** node = (Node<std::size_t>**)(&data[startingPointerIndex]);
	Node<std::size_t>* newNode = new (ptr) Node<std::size_t>(size, nullptr, nullptr);

	do
	{
		if ((*node)>newNode)
		{
			if ((*node) <= newNode + 1)
			{
				newNode->Next = (*node)->Next;
				newNode->Previous = (*node)->Previous;
				newNode->Value = (*node)->Value + size;
			}
			else
			{
				newNode->Next = (*node);
				newNode->Previous = (*node)->Previous;
				(*node)->Previous = newNode;
			}
			if (newNode->Previous != nullptr) newNode->Next->Previous = newNode;
			if (newNode->Next != nullptr) newNode->Next->Previous = newNode;
		}
		else
		{
			node = &((*node)->Next);
		}
	} while ((*node)->Next != nullptr);
}