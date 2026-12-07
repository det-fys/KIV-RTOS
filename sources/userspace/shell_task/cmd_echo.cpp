#include "cmd_echo.hpp"

#include <stdfile.h>

CEcho_Command::CEcho_Command() : ICommand("echo", "Echo the input text") {}

void CEcho_Command::Execute(CLine_Parser& line, uint32_t tty) const
{
    uint32_t len;
    const char* str = line.Read_String(len);
    if (!str)
        return;

    write(tty, str, len);
    write(tty, "\r\n", 2);
}

const TCommand_Arg* CEcho_Command::Get_Args() const
{
    static const TCommand_Arg args[] = {
        { "text", false, "Text to echo" },
        { nullptr } // terminator
    };

    return args;
}
