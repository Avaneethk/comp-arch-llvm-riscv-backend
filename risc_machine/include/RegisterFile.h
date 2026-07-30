#pragma once
//why do we need this , what happens if we do not use this in preprocessor stage

#include<vector>
#include<string>
//for fixed-width integer type (int8_t ,int64_t..)
#include<cstdint>

using namespace std;

class RegisterFile {
    public:
        static constexpr size_t NUM_REGISTERS=16; 
        // why are we using static const expt ??
        RegisterFile();

        //member function read const & write register value 
        int32_t read(size_t reg) const;
        void write(size_t reg,int32_t value);

        //reset registers
        void reset();

        //dump registers
        string dump() const;

    private:
        vector<int32_t> registers_;

        //validate register 
        void validateRegister(size_t reg) const;

};
