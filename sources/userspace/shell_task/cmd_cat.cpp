#include "cmd_cat.hpp"

#include <stdfile.h>
#include "utils.hpp"

CCat_Command::CCat_Command() : ICommand("cat", "Display the contents of a file") {}

void CCat_Command::Execute(CLine_Parser& line, uint32_t tty) const
{
    char buffer[128];

    uint32_t len;
    const char* filename = line.Read_String(len);
    if (!filename)
    {
        fputs(tty, "Missing file name.\r\n");
        return;
    }

    if (!Terminate_String(filename, len, buffer, sizeof(buffer)))
    {
        fputs(tty, "File name is too long.\r\n");
        return;
    }

    // read limit
    int limit = 2048; // no limit
    if (!line.Is_End_Of_Line()) {
        if (!line.Read_Int(limit)) {
            fputs(tty, "Invalid limit value.\r\n");
            return;
        }
    }

    // Open the file
    int fd = open(buffer, NFile_Open_Mode::Read_Only);

    if (fd < 0) {
        fputs(tty, "Failed to open file: ");
        fputs(tty, buffer);
        fputs(tty, "\r\n");
        return;
    }

    // Read and display the file contents
    int n;
    int total_read = 0;
    while ((n = read(fd, buffer, sizeof(buffer))) > 0) {
        write(tty, buffer, n);
        total_read += n;
        if (limit > 0 && total_read >= limit) {
            break;
        }
    }

    close(fd);
}

const TCommand_Arg* CCat_Command::Get_Args() const
{
    static const TCommand_Arg args[] = {
        { "filename", false, "Name of the file to display" },
        { "limit", true, "Limit on the number of bytes to read (default is 2048, 0=no limit)" },
        { nullptr } // terminator
    };

    return args;
}
