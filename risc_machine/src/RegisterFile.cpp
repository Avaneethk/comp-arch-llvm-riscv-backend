#include "RegisterFile.h"
#include <stdexcept>
#include <sstream>
#include <iomanip>

using namespace std;

//Initialize all the registers with 0 here NUM_REGISTERS 16
RegisterFile::RegisterFile() : registers_(NUM_REGISTERS,0) {}

int32_t RegisterFile::read(size_t reg) const {
    validateRegister(reg);
    return registers_[reg];
}

void RegisterFile::write(size_t reg,int32_t value)
{
    validateRegister(reg);
    registers_[reg]=value;
}

void RegisterFile::reset()
{
    fill(registers_.begin(),registers_.end(),0);
}

std::string RegisterFile::dump() const
{
    std::ostringstream oss;

    oss << "Registers:\n";

    for(size_t i = 0; i < NUM_REGISTERS; i++)
    {
        oss << "R "
            << std::setw(2) << std::setfill(' ') << i
            << ": "
            << std::setw(10) << std::setfill(' ') << registers_[i]
            << " (0x"
            << std::hex
            << std::setw(8) << std::setfill('0')
            << static_cast<uint32_t>(registers_[i])
            << std::dec
            << ")\n";
    }

    return oss.str();
}

void RegisterFile::validateRegister(size_t reg) const{
    if(reg >= NUM_REGISTERS)
    {
        throw std::out_of_range("Invalid register number "+std::to_string(reg));
    }
}