#include "line_parser.hpp"

namespace 
{

inline bool Is_Whitespace(char c) {
    return c == ' ' || c == '\t';
}

inline bool Is_Digit(char c) {
    return c >= '0' && c <= '9';
}

}

const char* CLine_Parser::Read_String(uint32_t& out_len)
{
    Skip_Whitespace();

    if (Is_End_Of_Line())
        return nullptr;

    const char* start = mPtr;
    while (!Is_End_Of_Line() && !Is_Whitespace(*mPtr)) {
        mPtr++;
    }

    out_len = mPtr - start;
    Skip_Whitespace(); // for Is_End_Of_Line() to work properly
    return start;
}

bool CLine_Parser::Read_Int(int &out_value)
{
    Skip_Whitespace();

    if (Is_End_Of_Line())
        return false;

    int value = 0;
    bool negative = false;
    
    if (*mPtr == '-') {
        negative = true;
        mPtr++;
    }

    if (Is_End_Of_Line() || !Is_Digit(*mPtr)) {
        return false; // sign without digits
    }

    while (!Is_End_Of_Line() && !Is_Whitespace(*mPtr)) {
        if (!Is_Digit(*mPtr)) {
            return false; // invalid char in number
        }

        value = value * 10 + (*mPtr - '0');
        mPtr++;
    }

    if (negative) {
        value = -value;
    }

    out_value = value;
    Skip_Whitespace(); // for Is_End_Of_Line() to work properly
    return true;
}

void CLine_Parser::Skip_Whitespace()
{
    while (!Is_End_Of_Line() && Is_Whitespace(*mPtr)) {
        mPtr++;
    }
}
