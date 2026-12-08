#include "cmd_display.hpp"

#include "utils.hpp"
#include <oled.h>

CDisplay_Command::CDisplay_Command() : ICommand("display", "Display text on OLED display") {}

void CDisplay_Command::Execute(uint32_t tty, uint32_t argc, const char* const* argv) const
{
    if (argc < 2)
    {
        Print_Usage(tty);
        return;
    }

    COLED_Display disp("DEV:oled");
    if (!disp.Is_Opened())
    {
        fputs(tty, "Failed to open OLED display\r\n");
        return;
    }

    disp.Clear(false);
    disp.Put_String(5, 8, argv[1]);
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
