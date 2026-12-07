#include "cmd_write.hpp"

#include <stdfile.h>
#include "utils.hpp"

CWrite_Command::CWrite_Command() : ICommand("write", "Write text to a file") {}

void CWrite_Command::Execute(CLine_Parser& line, uint32_t tty) const
{
    char buffer[256];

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

    const char* text = line.Read_String(len);
    if (!text)
    {
        fputs(tty, "Missing text.\r\n");
        return;
    }

    // Open the file for writing
    int fd = open(buffer, NFile_Open_Mode::Write_Only);
    if (fd < 0) {
        fputs(tty, "Failed to open file for writing: ");
        fputs(tty, buffer);
        fputs(tty, "\r\n");
        return;
    }

    // Write the text to the file
    write(fd, text, len);

    close(fd);
}

const TCommand_Arg* CWrite_Command::Get_Args() const
{
    static const TCommand_Arg args[] = {
        { "filename", false, "Name of the file to write to" },
        { "text", false, "Text to write to the file" },
        { nullptr } // Sentinel value
    };
    return args;
}
