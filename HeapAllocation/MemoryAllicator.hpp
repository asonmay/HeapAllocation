#include <cstddef>
#include <cstdint>
#include <array>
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
	template<typename T>
	void InsertPointer(T* ptr, int destinationIndex);
};

template <std::size_t Capacity>
template <typename T>
void MemoryAllicator<Capacity>::InsertPointer(T* ptr, int destinationIndex)
{
	T address = (T)ptr;
	uint8_t* bptr = &data[destinationIndex];
	T* destinationPtr = (T*)bptr;
	*destinationPtr = address;
}

template <std::size_t Capacity>
MemoryAllicator<Capacity>::MemoryAllicator()
{
	InsertPointer(data.data(), Capacity-1);
	Node<uint8_t>* node = new Node<uint8_t>(Capacity, nullptr, nullptr);
	InsertPointer(node, 0);
}

template <std::size_t Capacity>
void* MemoryAllicator<Capacity>::Allocate(std::size_t size)
{

}

template <std::size_t Capacity>
void MemoryAllicator<Capacity>::Free(void* ptr, std::size_t size)
{

}