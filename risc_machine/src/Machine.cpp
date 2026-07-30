#include "Machine.h"
#include <iostream>
#include <iomanip>
#include <limits>

Machine::Machine():registers_(),memory_(),program_(),pc_(0),zero_flag_(false),overflow_flag_(false),halted_(false) {}

void Machine::loadProgram(std::vector<std::unique_ptr<Instruction>> program)
{
    program_ = std::move(program);

    std::cout<<"Program is a vector of "<<program_.size() << "\n";

    reset();
}

void Machine::run() {
    halted_=false;
    pc_=0;

    std::cout<<"Starting the Program Exection \n"<<endl;
    int instruction_count=0;
    while(!halted_ && pc_ < program_.size())
    {
        if(!step())
        {
            halted_=true;
        }
        instruction_count++;
    }
    dumpState();
}

bool Machine::step()
{
    if(halted_ || pc_ >= program_.size())
    {
        return false;
    }

    size_t old_pc = pc_;

    std::cout << "PC: " << pc_ << "  "
              << program_[pc_]->toString() << "\n";

    bool continue_execution = program_[pc_]->execute(*this);

    if(pc_ != old_pc + 1 && pc_ != old_pc)
    {
        std::cout << "Jumped from PC "
                  << old_pc
                  << " to PC "
                  << pc_
                  << "\n";
    }

    return continue_execution;
}

void Machine::reset()
{
    registers_.reset();
    memory_.reset();
    pc_=0;
    zero_flag_=false;
    overflow_flag_=false;
    halted_=false;
}

void Machine::updateFlags(int32_t result,bool check_overflow,int32_t op1,int32_t op2)
{
    zero_flag_= (result==0); //set zero flag
    if(check_overflow)
    {
        bool op1_neg = op1 < 0;
        bool op2_neg = op2 < 0;
        bool result_neg = result<0;
        
        //adding 2 negative number yeilds positive & adding 2 positive yields negative
        overflow_flag_ = (!op1_neg && !op2_neg && result_neg) || (op1_neg && op2_neg && !result_neg);

    }

}

void Machine::dumpState() const {
    std::cout<< "\n"<<registers_.dump();
    std::cout<< "\n Flags:\n";
    std::cout<<"Zero: "<<(zero_flag_ ? "SET" : "CLEAR") <<"\n";
    std::cout<<"Overflow: "<<(overflow_flag_ ? "SET":"CLEAR") <<"\n";
    std::cout<<"PC: "<<pc_<<"\n";

}
