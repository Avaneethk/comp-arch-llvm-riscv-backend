#pragma once

#include "Instructions.h"
#include <string>
#include <vector>
#include <memory>
#include <map>

using namespace std;

class Assembler {
    public:
        Assembler();
        vector<unique_ptr<Instruction>> assemble(const string& filename);
        vector<unique_ptr<Instruction>> assembleFromString(const string& source);
        const vector<string>& getErrors() const {return errors_;}
    private:
        vector<string> errors_;
        map<string,size_t> labels_;

        void firstPass(const vector<string>& lines);
        unique_ptr<Instruction> parseLine(const string& line,size_t line_num);

        string trim(const string& str);
        vector<string> tokenize(const string& line);
        
        bool isRegister(const string& token,size_t& reg_num);
        bool isImmediate(const string& token,int32_t& value);
        bool isLabel(const string& token);

};