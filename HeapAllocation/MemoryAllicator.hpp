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
	void SetData(uint8_t* ptr, std::size_t size, uint8_t value);
};

template <std::size_t Capacity>
void MemoryAllicator<Capacity>::SetData(uint8_t* ptr, std::size_t size, uint8_t value)
{
	uint8_t* temp = (uint8_t*)ptr;
	while (temp < (uint8_t*)ptr + size)
	{
		*temp = value;
		temp++;
	}
}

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
	SetData((uint8_t*)&data[0], Capacity, 0);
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
		throw std::bad_alloc();
	}

	Node<std::size_t>* oldNode = *openSpace;
	Node<std::size_t>* newNode = new (((uint8_t*)(*openSpace)) + size) Node<std::size_t>(oldNode->Value - size, oldNode->Previous, oldNode->Next);
	*openSpace = newNode;
	if (newNode->Next != nullptr) newNode->Next->Previous = newNode;

	SetData((uint8_t*)oldNode, size, 67);

	return (void*)oldNode;
}

template <std::size_t Capacity>
void MemoryAllicator<Capacity>::Free(void* ptr, std::size_t size)
{
	Node<std::size_t>** node = (Node<std::size_t>**)(&data[startingPointerIndex]);
	SetData((uint8_t*)ptr, size, 0);

	do
	{
		if ((*node) > (Node<std::size_t>*)ptr)
		{
			Node<std::size_t> temp = **node;
			if ((uint8_t*)(*node) == (uint8_t*)ptr + size)
			{
				Node<std::size_t>* newNode = new (ptr) Node<std::size_t>(size + (*node)->Value, nullptr, nullptr);
				newNode->Next = temp.Next;
				newNode->Previous = temp.Previous;
				*node = newNode;
				if (newNode->Previous != nullptr) newNode->Previous->Next = newNode;
				if (newNode->Next != nullptr) newNode->Next->Previous = newNode;
			}
			else
			{
				Node<std::size_t>* newNode = new (ptr) Node<std::size_t>(size, nullptr, nullptr);
				newNode->Next = (*node);
				newNode->Previous = (*node)->Previous;
				(*node)->Previous = newNode;
				*node = newNode;
				if (newNode->Previous != nullptr) newNode->Previous->Next = newNode;
				if (newNode->Next != nullptr) newNode->Next->Previous = newNode;
			}

			
			Node<std::size_t>* newNode = (Node<std::size_t>*)ptr;
			if (newNode->Previous != nullptr && (uint8_t*)((newNode)->Previous) + ((newNode)->Previous)->Value == (uint8_t*)(newNode))
			{
				newNode->Value += (newNode->Previous)->Value;
				*(Node<std::size_t>*)newNode->Previous = *newNode;
			}
			break;
		}
		else
		{
			node = &((*node)->Next);
		}
	} while ((*node)->Next != nullptr);
}