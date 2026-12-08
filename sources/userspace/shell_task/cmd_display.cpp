#include "cmd_display.hpp"

#include <oled.h>
#include "utils.hpp"

CDisplay_Command::CDisplay_Command() : ICommand("display", "Display text on OLED display") {}

void CDisplay_Command::Execute(CLine_Parser& line, uint32_t tty) const
{
    uint32_t len = 0;
    auto text = line.Read_String(len);
    if (!text)
    {
        fputs(tty, "Invalid argument\r\n");
        return;
    }

    char buffer[64];
    if (!Terminate_String(text, len, buffer, sizeof(buffer)))
    {
        fputs(tty, "Text too long\r\n");
        return;
    }

    COLED_Display disp("DEV:oled");
    if (!disp.Is_Opened())
    {
        fputs(tty, "Failed to open OLED display\r\n");
        return;
    }

    disp.Clear(false);
    disp.Put_String(5, 8, buffer);
    disp.Flip();

    // sleep(2000000); // TODO: adjust

    // ~COLED_Display closes
}

const TCommand_Arg* CDisplay_Command::Get_Args() const
{
    static const TCommand_Arg args[] = {
        {"text", false, "Text to display"},
        {nullptr} // terminator
    };

    return args;
}
