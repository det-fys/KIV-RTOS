#pragma once

#include <hal/intdef.h>

enum class ELine_Parser_Error {
    None,
    End_Of_Line,
    String_Too_Long,
    Invalid_Escape_Sequence,
    Missing_Closing_Quote,
};

class CLine_Parser 
{
public:
    CLine_Parser(const char* str, uint32_t len) : mPtr(str), mEnd(str + len) {}

    ELine_Parser_Error Read_String(char* buf, uint32_t buf_size, uint32_t& out_len);
    bool Is_End_Of_Line() const { return mPtr >= mEnd; }

private:
    void Skip_Whitespace();

private:
    const char* mPtr;
    const char* const mEnd;

};
