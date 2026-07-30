#pragma once

#include "RegisterFile.h"
#include "Memory.h"
#include "Instructions.h"
#include <memory>
#include <vector>
#include <cstdint>

using namespace std;

class Machine {
    public:
        Machine();

        //Load program into instruction memory
        void loadProgram(vector<unique_ptr<Instruction>> program);
        //execute the loaded program
        void run();
        //step one instruction each time
        bool step();
        //reset 
        void reset();

        //register access
        RegisterFile& getRegisters() { return registers_;}
        const RegisterFile& getRegisters() const {return registers_;}

        //memory access
        Memory& getMemory() { return memory_;}
        const Memory& getMemory() const {return memory_;}

        // program counter
        size_t getPC() const {return pc_;}
        void setPC(size_t pc) {pc_=pc;}
        void incrementPC() {++pc_;}

        //status flags
        bool getZeroFlag() const {return zero_flag_;} // why are we using _ after the variable is this a std practise
        void setZeroFlag(bool flag) {overflow_flag_=flag;}
        bool getOverFlowFlag() const {return zero_flag_;}
        void setOverFlowFlag(bool flag) {overflow_flag_=flag;}

        //utilityflags
        void updateFlags(int32_t result,bool check_overflow=false,int32_t op1=0,int32_t op2=0);

        //Dump
        void dumpState() const;

    private:
        RegisterFile registers_;
        Memory memory_;
        vector<unique_ptr<Instruction>> program_;

        size_t pc_;
        bool zero_flag_;
        bool overflow_flag_;
        bool halted_;
        
};