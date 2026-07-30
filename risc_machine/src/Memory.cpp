#include "Memory.h"
#include <stdexcept>
#include <sstream>
#include <iomanip>

using namespace std;

Memory::Memory() : memory_(MEMORY_SIZE,0) {}

int32_t Memory::read(size_t address) const {
    validateAddress(address);
    return memory_[address];
}

void Memory::write(size_t address,int32_t value)
{
    validateAddress(address);
    memory_[address]=value;
}

void Memory::reset() {
    fill(memory_.begin(),memory_.end(),0);
}

//Implement memory dump later

void Memory::validateAddress(size_t address) const
{
    if(address >= MEMORY_SIZE)
    {
        throw std::out_of_range("Invalid memory access"+std::to_string(address));
    }
}