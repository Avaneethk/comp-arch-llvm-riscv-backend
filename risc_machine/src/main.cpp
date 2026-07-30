#include "Machine.h"
#include "Assembler.h"
#include <iostream>
#include <string>

int main(int argc,char* argv[])
{
    if(argc<2)
    {
        std::cerr << "Usage: "<<argv[0]<<" <assembly_file.asm> \n";
        return 1;
    }
    std::string filename = argv[1];

    Assembler assembler;
    Machine machine;

    std::cout<<"Assembling: "<< filename << "\n";

    //Assemble program
    auto program = assembler.assemble(filename);

    //check for errors in assembler 
    const auto& errors = assembler.getErrors();

    if(!errors.empty())
    {
        std::cerr<<"\n Assembly errors:\n";
        for(const auto& error:errors)
        {
            std::cerr<<" "<<error<<"\n";
        }
        return 1;
    }

    if(program.empty())
    {
        std::cerr <<"No instruction to execute \n";
        return 1;
    }
    std::cout<<"Assembled "<<program.size()<<"instructions \n";
    
    //machine.getMemory().write(100,5);
    //machine.getMemory().write(101,10);
    //machine.getMemory().write(102,15);
    machine.loadProgram(std::move(program));
    machine.run();


    return 0;
}