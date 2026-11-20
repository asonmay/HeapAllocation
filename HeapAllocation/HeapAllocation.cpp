#include <iostream>
#include "MemoryAllicator.hpp"
int main()
{
    MemoryAllicator<128> memory = MemoryAllicator<128>();
    int number = 32;
    int* numberPtr = (int*)memory.Allocate(number);
    int* fgds = (int*)memory.Allocate(10);    
    memory.Free(fgds, 10);
    memory.Free(numberPtr, 32);
    ;
}