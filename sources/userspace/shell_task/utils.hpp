#pragma once

#include <hal/intdef.h>
#include <stdstring.h>
#include <stdfile.h>

inline void fputs(uint32_t file, const char *string)
{
    write(file, string, strlen(string));
}

inline bool Terminate_String(const char* str, uint32_t len, char* buffer, uint32_t buffer_size)
{
    if (len >= buffer_size)
        return false;

    memcpy(str, buffer, len);
    buffer[len] = '\0';
    return true;
}

inline bool Strings_Equal(const char* a, const char* b)
{
    while (*a && *b)
    {
        if (*a != *b)
            return false;
        a++;
        b++;
    }

    return *a == *b;
}
