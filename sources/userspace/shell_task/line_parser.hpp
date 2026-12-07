#pragma once

#include <hal/intdef.h>

class CLine_Parser 
{
public:
    CLine_Parser(const char* str, uint32_t len) : mPtr(str), mEnd(str + len) {}

    const char* Read_String(uint32_t& out_len);
    bool Read_Int(int& out_value);

    bool Is_End_Of_Line() const { return mPtr >= mEnd; }

private:
    void Skip_Whitespace();

private:
    const char* mPtr;
    const char* const mEnd;

};
