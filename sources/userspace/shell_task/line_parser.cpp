#include "line_parser.hpp"

namespace 
{

inline bool Is_Whitespace(char c) {
    return c == ' ' || c == '\t';
}

inline bool Is_Digit(char c) {
    return c >= '0' && c <= '9';
}

inline char Get_Escaped_Char(char c) {
    switch (c) {
        case 'n': return '\n';
        case 'r': return '\r';
        case 't': return '\t';
        case '\\': return '\\';
        case '"': return '"';
        default: return '\0'; // invalid escape sequence
    }
}

}

ELine_Parser_Error CLine_Parser::Read_String(char* buf, uint32_t buf_size, uint32_t& out_len)
{
    Skip_Whitespace();

    out_len = 0;

    if (Is_End_Of_Line())
        return ELine_Parser_Error::End_Of_Line;

    const bool in_quotes = *mPtr == '"';
    if (in_quotes) {
        mPtr++; // skip opening quote
    }
    
    bool is_escaped = false;

    while (!Is_End_Of_Line() && (in_quotes ? (*mPtr != '"' && !is_escaped) : !Is_Whitespace(*mPtr))) {
        char c = *(mPtr++);

        if (!is_escaped && c == '\\') {
            is_escaped = true;
            continue;
        }
    
        if (out_len >= buf_size)
            return ELine_Parser_Error::String_Too_Long;

        if (is_escaped) {
            c = Get_Escaped_Char(c);
            if (!c)
                return ELine_Parser_Error::Invalid_Escape_Sequence;
            
            is_escaped = false;
        }
        
        buf[out_len++] = c;
    }

    if (in_quotes) {
        if (Is_End_Of_Line())
            return ELine_Parser_Error::Missing_Closing_Quote; // missing closing quote
        
        mPtr++; // skip closing quote
    }
    
    Skip_Whitespace(); // for Is_End_Of_Line() to work properly
    return ELine_Parser_Error::None;
}

void CLine_Parser::Skip_Whitespace()
{
    while (!Is_End_Of_Line() && Is_Whitespace(*mPtr)) {
        mPtr++;
    }
}
