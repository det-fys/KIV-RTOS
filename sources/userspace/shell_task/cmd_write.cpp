#include "cmd_write.hpp"

#include "utils.hpp"
#include <stdfile.h>

CWrite_Command::CWrite_Command() : ICommand("write", "Write text to a file") {}

void CWrite_Command::Execute(uint32_t tty, uint32_t argc, const char* const* argv) const
{
    if (argc < 3)
    {
        Print_Usage(tty);
        return;
    }

    // open the file for writing
    uint32_t fd = open(argv[1], NFile_Open_Mode::Write_Only);
    if (fd == Invalid_Handle)
    {
        fputs(tty, "Failed to open file for writing: ");
        fputs(tty, argv[1]);
        fputs(tty, "\r\n");
        return;
    }

    // write the text to the file
    fputs(fd, argv[2]);

    close(fd);
}

const TCommand_Arg* CWrite_Command::Get_Args() const
{
    static const TCommand_Arg args[] = {
        {"filename", false, "Name of the file to write to"},
        {"text", false, "Text to write to the file"},
        {nullptr} // Sentinel value
    };
    return args;
}
