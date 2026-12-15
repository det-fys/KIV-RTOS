#include "cmd_cat.hpp"

#include "utils.hpp"
#include <stdfile.h>
#include <stdstring.h>

CCat_Command::CCat_Command() : ICommand("cat", "Display the contents of a file") {}

void CCat_Command::Execute(uint32_t tty, uint32_t argc, const char* const* argv) const
{
    if (argc < 2)
    {
        Print_Usage(tty);
        return;
    }

    // read limit
    int limit = 2048; // default limit
    if (argc >= 3)
    {
        limit = atoi(argv[2]);
    }

    // Open the file
    uint32_t fd = open(argv[1], NFile_Open_Mode::Read_Only);
    if (fd == Invalid_Handle)
    {
        fputs(tty, "Failed to open file: ");
        fputs(tty, argv[1]);
        fputs(tty, "\r\n");
        return;
    }

    // Read and display the file contents
    int n;
    int total_read = 0;
    char buffer[128];
    while ((n = read(fd, buffer, sizeof(buffer))) > 0)
    {
        write(tty, buffer, n);
        total_read += n;
        if (limit > 0 && total_read >= limit)
        {
            break;
        }
    }

    close(fd);
}

const TCommand_Arg* CCat_Command::Get_Args() const
{
    static const TCommand_Arg args[] = {
        {"filename", false, "Name of the file to display"},
        {"limit", true, "Limit on the number of bytes to read (default is 2048, 0=no limit)"},
        {nullptr} // terminator
    };

    return args;
}
