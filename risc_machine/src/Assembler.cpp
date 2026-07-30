#include "Assembler.h"
#include "Instructions.h"
#include "RegisterFile.h"
#include <sstream>
#include <fstream>
#include <algorithm> //??
#include <cctype> // ??
#include <iostream>

Assembler::Assembler() {}

std::vector<std::unique_ptr<Instruction>> Assembler::assemble(const std::string& filename)
{
    std::ifstream file(filename);
    if(!file)
    {
        errors_.push_back("Cannot open file"+filename);
        return {}; // can I return 1 ?
    }

    std::string source;
    std::string line;

    while(std::getline(file,line))
    {
        source+= line+ "\n";
    }
    return assembleFromString(source);
}

std::vector<std::unique_ptr<Instruction>> Assembler::assembleFromString(const std::string& source)
{
    errors_.clear();
    labels_.clear();

    //split into lines
    std::vector<std::string> lines;
    std::istringstream iss(source);
    std::string line;

    while(std::getline(iss,line))
    {
        lines.push_back(line);
    }

    std::cout<<"Labels collection \n";
    firstPass(lines);

    if(!labels_.empty())
    {
        std::cout<< "Found Labels : \n";
        for(const auto& [label,addr]:labels_)
        {
            std::cout<<" "<<label<<"->instruction #"<<addr<<"\n";
        }
    }

    std::cout<<"Parse instruction"<<"\n";
    std::vector<std::unique_ptr<Instruction>> program;
    for(size_t i=0;i<lines.size();++i)
    {
        auto instr=parseLine(lines[i],i+1);
        if(instr)
        {
            //std::cout<<"["<<program.size()<<"]"<<instr->toString()<<"\n";
            program.push_back(std::move(instr));
        }
    }
    std::cout<<"\n Total instruction assembled: "<<program.size()<<"\n";
    
    /* add print 
    if(!labels_.empty())
    {

    }
    */
    return program;

}

void Assembler::firstPass(const std::vector<std::string>& lines)
{
    size_t instruction_count = 0;

    for(const auto& line : lines)
    {
        std::string trimmed = trim(line);

        if(trimmed.empty())
            continue;

        // Remove comments
        size_t comment_pos = trimmed.find(';');
        if(comment_pos != std::string::npos)
        {
            trimmed = trim(trimmed.substr(0, comment_pos));
        }

        if(trimmed.empty())
            continue;

        // Check label
        size_t colon_pos = trimmed.find(':');

        if(colon_pos != std::string::npos)
        {
            std::string label = trim(trimmed.substr(0, colon_pos));

            labels_[label] = instruction_count;

            // Anything after ':' is an instruction
            std::string instruction = trim(trimmed.substr(colon_pos + 1));

            if(!instruction.empty())
            {
                instruction_count++;
            }
        }
        else
        {
            instruction_count++;
        }
    }
}
std::unique_ptr<Instruction> Assembler::parseLine(const std::string& line,size_t line_num)
{
    std::string trimmed=trim(line);

    if(trimmed.empty() || trimmed[0]==';')
    {
        return nullptr;
    }

    //remove comments
    size_t comment_pos = trimmed.find(';');
    if(comment_pos != std::string::npos)
    {
        trimmed = trim(trimmed.substr(0,comment_pos));
        if(trimmed.empty())
        {
            return nullptr;
        }
    }

    //remove label if present
    size_t colon_pos = trimmed.find(':');
    if(colon_pos != std::string::npos)
    {
        trimmed=trim(trimmed.substr(colon_pos+1));
        if(trimmed.empty() || trimmed[0]==';')
        {
            return nullptr;
        }
    }
    //Tokenize
    auto tokens=tokenize(trimmed);
    if(tokens.empty())
    {
        return nullptr;
    }
    std::string opcode=tokens[0];

    std::transform(opcode.begin(),opcode.end(),opcode.begin(),::toupper);

    try {
        if(opcode == "HALT")
        {
            return std::make_unique<HaltInstruction>();

        }
        if(opcode =="LOAD")
        {
            if(tokens.size()<3)
            {
                errors_.push_back("Line"+std::to_string(line_num)+": LOAD requires 2 operands");
                return nullptr;
            }
            size_t dest_reg;
            if(!isRegister(tokens[1],dest_reg))
            {
                errors_.push_back("Line "+std::to_string(line_num)+": Invalid destination register");
                return nullptr;
            }

            int32_t imm;
            if(isImmediate(tokens[2],imm))
            {
                return std::make_unique<LoadInstruction>(dest_reg,imm);
            }

            //check for indirect [R#]
            if(tokens[2][0]=='['&& tokens[2].back()==']')
            {
                std::string reg_str=tokens[2].substr(1,tokens[2].size()-2);
                size_t src_reg;
                if(isRegister(reg_str,src_reg))
                {
                    return std::make_unique<LoadInstruction>(dest_reg,src_reg,LoadMode::Indirect);
            
                }
            }

            //Direct register
            size_t src_reg;
            if(isRegister(tokens[2],src_reg))
            {
                return std::make_unique<LoadInstruction>(dest_reg,src_reg,LoadMode::Direct);
            }

            errors_.push_back("Line"+std::to_string(line_num)+": Invalid LOAD operand");
            return nullptr;
        }

        if(opcode == "STORE")
        {
            if(tokens.size()<3)
            {
                errors_.push_back("Line"+std::to_string(line_num)+": STORE requires 2 operands");
                return nullptr;
            }
            size_t src_reg;
            if(!isRegister(tokens[1],src_reg))
            {
                errors_.push_back("Line"+std::to_string(line_num)+ ":Invalid source register");
            }

            //check for [add] or [R#]
            if(tokens[2][0]=='[' && tokens[2].back()==']'){
                std::string add_str = tokens[2].substr(1,tokens[2].size()-2);

                size_t addr_reg;
                if(isRegister(add_str,addr_reg))
                {
                    return std::make_unique<StoreInstruction>(src_reg,addr_reg,StoreMode::Indirect);
                }
                else
                {
                    //stoul ->string to unsigned long integer
                    size_t addr=std::stoul(add_str);
                    return std::make_unique<StoreInstruction>(src_reg,addr,StoreMode::Direct);
                }
                errors_.push_back("Line"+std::to_string(line_num)+":STORE required add or reg");
                return nullptr;
            }
        }

        if(opcode=="ADD" || opcode=="SUB")
        {
            if(tokens.size()<4)
            {
                errors_.push_back("Line"+std::to_string(line_num)+": "+opcode + "requires 3 operands");
                return nullptr;
            }
            ArithmeticOp op =(opcode == "ADD") ? ArithmeticOp::ADD : ArithmeticOp::SUB;

            size_t dest,src1;
            if(!isRegister(tokens[1],dest) || !isRegister(tokens[2],src1)){
                errors_.push_back("Line" + std::to_string(line_num)+":Invalid register operands");
                return nullptr;
            }
            int32_t imm;
            if(isImmediate(tokens[3],imm))
            {
                return ArithmeticInstruction::createImmediate(op,dest,src1,imm);
            }
            size_t src2;
            if(isRegister(tokens[3],src2))
            {
                return ArithmeticInstruction::createRegister(op,dest,src1,src2);
            }

            errors_.push_back("Line"+std::to_string(line_num)+":Invalid third operand");
            return nullptr;

        }
        if(opcode=="CMP")
        {
            if(tokens.size()<3)
            {
                errors_.push_back("Line"+std::to_string(line_num)+": CMP requires 2 operands");
                return nullptr;
            }

            size_t reg1;
            if(!isRegister(tokens[1],reg1))
            {
                errors_.push_back("Line"+std::to_string(line_num)+": Invalid first operand");
                return nullptr;

            }

            int32_t imm;
            if(isImmediate(tokens[2],imm))
            {
                return CompareInstruction::createImmediate(reg1,imm);
            }

            size_t reg2;
            if(isRegister(tokens[2],reg2))
            {
                return CompareInstruction::createRegister(reg1,reg2);
            }

            errors_.push_back("Line"+std::to_string(line_num)+":Invalid second operand");
            return nullptr;

        }
        if(opcode=="JMP")
        {
            if(tokens.size()<2)
            {
                errors_.push_back("Line"+std::to_string(line_num)+":JMP requires target");
                return nullptr;
            }
            JumpCondition cond = JumpCondition::UNCONDITIONAL;
            size_t target_token_idx=1;

            if(tokens.size()>=3)
            {
                std::string condition=tokens[1];
                std::transform(condition.begin(),condition.end(),condition.begin(),::toupper);

                if(condition == "Z")
                {
                    cond=JumpCondition::ZERO;
                    target_token_idx=2;
                } else if (condition == "NZ") {
                    cond=JumpCondition::NOT_ZERO;
                    target_token_idx=2;
                } else if (condition == "O") {
                    cond=JumpCondition::OVERFLOW;
                    target_token_idx=2;
                } else if (condition == "NO") {
                    cond=JumpCondition::NOT_OVERFLOW;
                    target_token_idx=2;
                } else 
                {
                    target_token_idx=1;
                }
            }

            //check if target is a label
            std::string target_str=tokens[target_token_idx];
            if(isLabel(target_str))
            {
                auto it=labels_.find(target_str);
                if(it != labels_.end())
                {
                    return std::make_unique<JumpInstruction>(cond,it->second);
                }
                else
                {
                    errors_.push_back("Line"+std::to_string(line_num)+": Undefined label: "+target_str);
                    return nullptr;
                }
            }
            else
            {
                size_t target=std::stoul(target_str);
                return std::make_unique<JumpInstruction>(cond,target);
            }

        }
        errors_.push_back("Line"+std::to_string(line_num)+": unknown opcode:"+opcode);
        return nullptr;
       
        
    }catch(const std::exception& e)
    {
        errors_.push_back("Line"+std::to_string(line_num)+":"+e.what());
        return nullptr;
    }
}

std::string Assembler::trim(const std::string& str)
{
    size_t start=str.find_first_not_of("\t\r\n");
    if(start==std::string::npos)
    {
        return "";
    }
    size_t end=str.find_last_not_of("\t\r\n");
    return str.substr(start,end-start+1);
}

std::vector<std::string> Assembler::tokenize(const std::string& line)
{
    std::vector<std::string> tokens;
    std::string token;
    bool in_bracket=false;

    for(char c:line)
    {
        if(c==';' && !in_bracket)
        {
            break;
        }
        if(c=='['){
            in_bracket=true;
        } else if(c==']')
        {
            in_bracket=false;
        }
        if(c==','|| (std::isspace(c) && !in_bracket))
        {
            if(!token.empty())
            {
                tokens.push_back(token);
                token.clear();
            }
            //else
            //{
                continue;
            //}
        }
        token+=c;
    }
    if(!token.empty())
    {
        tokens.push_back(token);
    }
    return tokens;
}

bool Assembler::isRegister(const std::string& token,size_t& reg_num)
{
    if(token.empty() || (token[0] != 'R' && token[0] !='r'))
    {
        return false;
    }
    try{
        reg_num=std::stoul(token.substr(1));
        return reg_num<RegisterFile::NUM_REGISTERS;
    } catch(...){
        return false;
    }

}

bool Assembler::isImmediate(const std::string& token,int32_t& value)
{
    if(token.empty() || token[0] != '#')
    {
        return false;
    }
    try{
        value=std::stoi(token.substr(1));
        return true;
    }catch(...)
    {
        return false;
    }
}

bool Assembler::isLabel(const std::string& token)
{
    if(token.empty())
    {
        return false;
    }
    return std::isalpha(token[0]) && token[0] !='R' && token[0] !='r';
}

