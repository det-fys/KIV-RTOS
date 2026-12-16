#include "cmd_display.hpp"

#include "utils.hpp"
#include <oled.h>

CDisplay_Command::CDisplay_Command() : ICommand("display", "Display text on OLED display"), mDisplay() {};

void CDisplay_Command::Execute(uint32_t tty, uint32_t argc, const char* const* argv)
{
    if (argc < 2)
    {
        Print_Usage(tty);
        return;
    }

    if (Strings_Equal(argv[1], "on"))
    {
        Open_Display(tty);
        return;
    }
    if (Strings_Equal(argv[1], "off"))
    {
        Close_Display(tty);
        return;
    }

    
    if (Strings_Equal(argv[1], "write"))
    {
        if (argc < 3)
        {
            Print_Usage(tty);
            return;
        }

        Write_Display(tty, argv[2]);
        return;
    }

    Print_Usage(tty);
}

void CDisplay_Command::Open_Display(uint32_t tty)
{
    if (mDisplay.Is_Opened())
    {
        fputs(tty, "Error: OLED display already on\r\n");
        return;
    }

    if (!mDisplay.Open())
    {
        fputs(tty, "Error: Failed to initialize OLED display\r\n");
        Close_Display(tty);
        return;
    }
}

void CDisplay_Command::Close_Display(uint32_t tty)
{
    if (!mDisplay.Is_Opened())
    {
        fputs(tty, "Error: OLED display is already off\r\n");
        return;
    }

    mDisplay.Close();
}

void CDisplay_Command::Write_Display(uint32_t tty, const char* text)
{
    if (!mDisplay.Is_Opened())
    {
        fputs(tty, "Error: OLED display is off\r\n");
        return;
    }

    mDisplay.Clear(false);
    mDisplay.Put_String(5, 8, text);
    mDisplay.Flip();
}

const TCommand_Arg* CDisplay_Command::Get_Args() const
{
    static const TCommand_Arg args[] = {
        {"on|off|write", false, "Command to turn the display on, off, or write text"},
        {"text", true, "Text to display (required if command is 'write')"},
        {nullptr} // terminator
    };

    return args;
}
