#pragma once

#include<cstdint>
#include<memory> // for unique pointer usage RAII no copy transfer of ownership (move)
#include<string>

using namespace std;
//test it by commenting this , for reducing compilation dependencies 
class Machine;  //?? 

//Abstract Base class Instruction using strategy pattern ? why use strategy pattern ?
//All instruction share same interface (execute , toString, clone)
//Machine can work with any instruction without knowing its type

class Instruction{
    public:
        //virtual destructor 
        virtual ~Instruction() = default;
        //Pure virtual function -> makes this a abstract class 
        //Execute the instruction of a given machine 
        
        //Pass machine by reference (Dependency Injection pattern)
        virtual bool execute(Machine& machine)=0;
        //For debugging
        virtual std::string toString() const = 0;
        //virtual clone method (Prototype patten)
        virtual unique_ptr<Instruction> clone() const =0;
};

//using enum class for defining instruction study the benefits of enum  class?

enum class LoadMode {
    Immediate, // Load R1,#0;
    Direct,    // Load R1,R2;
    Indirect   // Load R1,[R2] ->load from the memory address in R2
};

enum class StoreMode {
    Direct,  //STORE R1,addr 
    Indirect //STORE R1,[R2]
};

enum class ArithmeticOp {
    ADD,
    SUB
};

enum class JumpCondition {
    UNCONDITIONAL,
    ZERO,
    NOT_ZERO,
    OVERFLOW,
    NOT_OVERFLOW
};


//Halt Instruction 
class HaltInstruction : public Instruction {
    public:
        HaltInstruction()=default;
        bool execute (Machine& machine); 
        std::string toString() const override;
        unique_ptr<Instruction> clone() const override;
};


//Load Instruction
class LoadInstruction: public Instruction {
    public:
        //constructor for Immediate mode : LOAD R1,#42
        LoadInstruction(size_t dest_reg,size_t src_reg,LoadMode mode);
        LoadInstruction(size_t dest_reg,int32_t immediate);

        bool execute(Machine& machine) override;
        std::string toString() const override;
        unique_ptr<Instruction> clone() const override;
    private:
        //member variables 
        size_t dest_reg_; //destination index 
        size_t src_reg_;  //source register
        int32_t immediate_; //Immediate value
        LoadMode mode_; //which addressing mode to use 
};


//Store Instruction
class StoreInstruction: public Instruction {
    public:
        StoreInstruction(size_t src_reg,size_t addr_or_reg,StoreMode mode);

        bool execute(Machine& machine) override;
        std::string toString() const override;
        unique_ptr<Instruction> clone() const override;
    private:
        size_t src_reg_;
        size_t addr_or_reg_;
        StoreMode mode_;

};

//Arithmetic Instruction
class ArithmeticInstruction : public Instruction {
    public:
        // Undersatnd Factory method deeply here?? here return type is unique pointer
        static unique_ptr<ArithmeticInstruction> createRegister(
            ArithmeticOp op,size_t dest_reg,size_t src1_reg,size_t src2_reg
        );
        static unique_ptr<ArithmeticInstruction> createImmediate(
            ArithmeticOp op,size_t dest_reg,size_t src1_reg,int32_t immediate
        );

        bool execute(Machine& machine) override;
        std::string toString() const override;
        unique_ptr<Instruction> clone() const override; //get complete clarity of clone and how is this making an impact
    private: 
        //Deep dive into the constructor ambiguity
        ArithmeticInstruction(ArithmeticOp op,size_t dest_reg,size_t src1_reg,size_t src2_reg,bool use_imm,int32_t imm);

        ArithmeticOp op_; //ADD or SUB
        size_t dest_reg_; // Destination register
        size_t src1_reg_; // First source register
        size_t src2_reg_; // Second source register
        int32_t immediate_; //Immediate Value
        bool use_immediate_; // if true then use_immediate_ else src2_reg_

};

//Compare Instruction
class CompareInstruction: public Instruction {
    public: 
        static unique_ptr<CompareInstruction> createRegister(size_t reg1,size_t reg2);
        static unique_ptr<CompareInstruction> createImmediate(size_t reg,int32_t immediate);

        bool execute(Machine& machine) override;
        string toString() const override;
        unique_ptr<Instruction> clone() const override;
    private:
        //private constructor - use factory methods ?? 
        CompareInstruction(size_t reg1,size_t reg2,bool use_imm,int32_t imm);

        size_t reg1_;
        size_t reg2_;
        int32_t immediate_;
        bool use_immediate_;
};

//Jump Instruction

class JumpInstruction : public Instruction {
    public:
        JumpInstruction(JumpCondition condition,size_t target_address);
        bool execute(Machine& machine) override;
        string toString() const override;
        unique_ptr<Instruction> clone() const override;

    private:
        JumpCondition condition_; //when to Jump
        size_t target_address_;  // which instruction to jump
};
