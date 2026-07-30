#pragma once

#include<vector>
#include<cstdint>
#include<string>

using namespace std;

class Memory{
    public:
        static constexpr size_t MEMORY_SIZE=4096; //4KB
        Memory();
        
        //read and write member function
        int32_t read(size_t address) const;
        void write(size_t address,int32_t value);

        //reset
        void reset();

        //memory dump
        //string dump(size_t start,size_t count) const;
    private:
        vector<int32_t> memory_;
        void validateAddress(size_t address) const;

};