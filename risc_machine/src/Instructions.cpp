#include "Instructions.h"
#include "Machine.h"
#include <sstream>

//Halt Instruction
bool HaltInstruction::execute(Machine& machine) {
    (void) machine; //why do we need this ?
    return false;
}
std::string HaltInstruction::toString() const {
    return "HALT";
}
std::unique_ptr<Instruction> HaltInstruction::clone() const {
    return std::make_unique<HaltInstruction>();
}

//Load Instruction
LoadInstruction::LoadInstruction(size_t dest_reg,int32_t immediate):dest_reg_(dest_reg),src_reg_(0),immediate_(immediate),mode_(LoadMode::Immediate) {}

LoadInstruction::LoadInstruction(size_t dest_reg,size_t src_reg,LoadMode mode):dest_reg_(dest_reg),src_reg_(src_reg),immediate_(0),mode_(mode) {}

bool LoadInstruction::execute(Machine& machine) {
    int32_t value=0;
    switch(mode_) {
        case LoadMode::Immediate:
            value=immediate_;
            break;
        case LoadMode::Direct:
            value=machine.getRegisters().read(src_reg_);
            break;
        case LoadMode::Indirect:{
            size_t address=static_cast<size_t>(machine.getRegisters().read(src_reg_));
            value=machine.getMemory().read(address);
            break;
        }
    }

    machine.getRegisters().write(dest_reg_,value);
    machine.incrementPC();
    return true;
}

std::string LoadInstruction::toString() const {
    std::ostringstream oss;
    oss<<"Load R "<<dest_reg_<<",";
    switch(mode_) {
        case LoadMode::Immediate:
            oss<<"#"<<immediate_;
            break;
        case LoadMode::Direct:
            oss<<"R"<<src_reg_;
            break;
        case LoadMode::Indirect:
            oss<<"[R"<<src_reg_<<"]";
            break;
    }
    return oss.str();
}

std::unique_ptr<Instruction> LoadInstruction::clone() const {
    if(mode_ == LoadMode::Immediate)
    {
        return std::make_unique<LoadInstruction>(dest_reg_,immediate_);  
    }
    else 
    {
        return std::make_unique<LoadInstruction>(dest_reg_,src_reg_,mode_);
    }
}

//Store Instruction
StoreInstruction::StoreInstruction(size_t src_reg,size_t addr_or_reg, StoreMode mode): 
src_reg_(src_reg),addr_or_reg_(addr_or_reg),mode_(mode) {}

bool StoreInstruction::execute(Machine& machine)
{
    int32_t value=machine.getRegisters().read(src_reg_);
    size_t address;

    switch(mode_) {
        case StoreMode::Direct:
            address=addr_or_reg_;
            break;
        case StoreMode::Indirect:
            address=static_cast<size_t>(machine.getRegisters().read(addr_or_reg_));
            break;
    }

    machine.getMemory().write(address,value);
    machine.incrementPC();
    return true;
}

std::string StoreInstruction::toString() const {
    std::ostringstream oss;
    oss<<"STORE R" << src_reg_ <<",";
    if(mode_ == StoreMode::Indirect)
    {
        oss<< "["<<addr_or_reg_<<"]";
    }
    else
    {
        oss<<"[R"<<addr_or_reg_<<"]";
    }
    return oss.str();
}

std::unique_ptr<Instruction> StoreInstruction::clone() const {
    return std::make_unique<StoreInstruction>(src_reg_,addr_or_reg_,mode_);
}

//Arithmetic Instruction
//Why do we need private constructor
ArithmeticInstruction::ArithmeticInstruction(ArithmeticOp op,size_t dest_reg,size_t src1_reg,size_t src2_reg,bool use_imm,int32_t imm):op_(op),dest_reg_(dest_reg),src1_reg_(src1_reg),src2_reg_(src2_reg),immediate_(imm),use_immediate_(use_imm) {}

//Factory methods
std::unique_ptr<ArithmeticInstruction> ArithmeticInstruction::createRegister(ArithmeticOp op,size_t dest_reg,size_t src1_reg,size_t src2_reg) {
    return std::unique_ptr<ArithmeticInstruction>(
        new ArithmeticInstruction(op,dest_reg,src1_reg,src2_reg,false,0)
    );
}
std::unique_ptr<ArithmeticInstruction> ArithmeticInstruction::createImmediate(ArithmeticOp op,size_t dest_reg,size_t src1_reg,int32_t immediate) {
    return std::unique_ptr<ArithmeticInstruction>(
        new ArithmeticInstruction(op,dest_reg,src1_reg,0,true,immediate)
    );
}

bool ArithmeticInstruction::execute(Machine& machine) {
    int32_t operand1 = machine.getRegisters().read(src1_reg_);
    int32_t operand2 = use_immediate_? immediate_:machine.getRegisters().read(src2_reg_);
    int32_t result=0;
    switch(op_) {
        case ArithmeticOp::ADD:
            result=operand1+operand2;
            break;
        case ArithmeticOp::SUB:
            result=operand1-operand2;
            break;
    }

    machine.getRegisters().write(dest_reg_,result);
    machine.updateFlags(result,true,operand1,operand2);
    machine.incrementPC();

    return true;
}

std::string ArithmeticInstruction::toString() const {
    std::ostringstream oss;
    oss<< (op_==ArithmeticOp::ADD?"ADD":"SUB")
    << "R"<<dest_reg_
    <<", R"<<src1_reg_
    <<",";
    if(use_immediate_)
    {
        oss<<"#"<<immediate_;
    }
    else
    {
        oss<<"R"<<src2_reg_;
    }
    return oss.str();
}

std::unique_ptr<Instruction> ArithmeticInstruction::clone() const {
    if(use_immediate_)
    {
        return createImmediate(op_,dest_reg_,src1_reg_,immediate_);
    }
    else
    {
        return createRegister(op_,dest_reg_,src1_reg_,src2_reg_);
    }
}

//compare instruction
CompareInstruction::CompareInstruction(size_t reg1,size_t reg2,bool use_imm,int32_t imm):reg1_(reg1),reg2_(reg2),immediate_(imm),use_immediate_(use_imm) {}

std::unique_ptr<CompareInstruction> CompareInstruction::createRegister(size_t reg1,size_t reg2 ){
    return std::unique_ptr<CompareInstruction>(new CompareInstruction(reg1,reg2,false,0));
}

std::unique_ptr<CompareInstruction> CompareInstruction::createImmediate(size_t reg,int32_t immediate){
    return std::unique_ptr<CompareInstruction>(new CompareInstruction(reg,0,true,immediate));
}

bool CompareInstruction::execute(Machine& machine) {
    int32_t val1=machine.getRegisters().read(reg1_);
    int32_t val2=use_immediate_ ? immediate_ : machine.getRegisters().read(reg2_);

    int32_t result=val1-val2;
    machine.updateFlags(result,true,val1,val2);
    machine.incrementPC();

    return true;
}

std::string CompareInstruction::toString() const {
    std::ostringstream oss;
    oss<<"CMP R"<<reg1_<<",";
    if(use_immediate_)
    {
        oss<<"#"<<immediate_;
    }
    else
    {
        oss<<"R"<<reg2_;
    }
    return oss.str();
}

std::unique_ptr<Instruction> CompareInstruction::clone() const {
    if(use_immediate_)
    {
        return createImmediate(reg1_,immediate_);
    }
    else
    {
        return createRegister(reg1_,reg2_);
    }
}

//Jump instruction
JumpInstruction::JumpInstruction(JumpCondition condition,size_t target_address):condition_(condition),target_address_(target_address) {}

bool JumpInstruction::execute(Machine& machine)
{
    bool should_jump=false;
    switch(condition_) {
        case JumpCondition::UNCONDITIONAL:
            should_jump=true;
            break;
        case JumpCondition::ZERO:
            should_jump=machine.getZeroFlag();
            break;
        case JumpCondition::NOT_ZERO:
            should_jump=!machine.getZeroFlag();
            break;
        case JumpCondition::OVERFLOW:
            should_jump=machine.getOverFlowFlag();
            break;
        case JumpCondition::NOT_OVERFLOW:
            should_jump=!machine.getOverFlowFlag();
            break;
        
    }
    if(should_jump) {
        machine.setPC(target_address_);
    }
    else{
        machine.incrementPC();
    }
    return true;
}

std::string JumpInstruction::toString() const
{
    std::ostringstream oss;
    oss << "JMP";
    switch(condition_)
    {
        case JumpCondition::UNCONDITIONAL:
            break;
        case JumpCondition::ZERO:
            oss<< "Z, ";
            break;
        case JumpCondition::NOT_ZERO:
            oss<<"NZ, ";
            break;
        case JumpCondition::OVERFLOW:
            oss<<"O, ";
            break;
        case JumpCondition::NOT_OVERFLOW:
            oss<<"NO, ";
            break;
    }

    oss<<" "<<target_address_;
    return oss.str();

}

std::unique_ptr<Instruction> JumpInstruction::clone() const {
    return std::make_unique<JumpInstruction>(condition_,target_address_);
}