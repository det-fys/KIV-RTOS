#include "cmd_echo.hpp"

#include <stdfile.h>
#include "utils.hpp"

CEcho_Command::CEcho_Command() : ICommand("echo", "Echo the input text") {}

void CEcho_Command::Execute(uint32_t tty, uint32_t argc, const char* const* argv) const
{
    if (argc < 2)
    {
        Print_Usage(tty);
        return;
    }

    fputs(tty, argv[1]);
    fputs(tty, "\r\n");
}

const TCommand_Arg* CEcho_Command::Get_Args() const
{
    static const TCommand_Arg args[] = {
        { "text", false, "Text to echo" },
        { nullptr } // terminator
    };

    return args;
}
