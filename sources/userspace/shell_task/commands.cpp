#include "commands.hpp"

#include <stdfile.h>

#include "utils.hpp"

#include "cmd_cat.hpp"
#include "cmd_display.hpp"
#include "cmd_echo.hpp"
#include "cmd_help.hpp"
#include "cmd_reboot.hpp"
#include "cmd_wait_pin.hpp"
#include "cmd_write.hpp"

namespace
{

const CCat_Command sCat_Command;
const CDisplay_Command sDisplay_Command;
const CEcho_Command sEcho_Command;
const CHelp_Command sHelp_Command;
const CReboot_Command sReboot_Command;
const CWait_Pin_Command sWait_Pin_Command;
const CWrite_Command sWrite_Command;

const ICommand* sCommands[] = {&sCat_Command,    &sDisplay_Command,  &sEcho_Command, &sHelp_Command,
                               &sReboot_Command, &sWait_Pin_Command, &sWrite_Command};

} // namespace

void Execute_Line(uint32_t tty, const char* line_str, uint32_t len)
{
    constexpr uint32_t Args_Buffer_Size = 128;
    constexpr uint32_t Max_Args = 8;

    static char args_buffer[Args_Buffer_Size];
    static const char* argv[Max_Args];

    uint32_t argc = 0;
    uint32_t args_buffer_len = 0;

    CLine_Parser line(line_str, len);

    while (!line.Is_End_Of_Line())
    {
        if (argc >= Max_Args)
        {
            fputs(tty, "Error: Too many arguments\r\n");
            return;
        }

        if (args_buffer_len >= Args_Buffer_Size)
        {
            fputs(tty, "Error: Arguments too long\r\n");
            return;
        }

        uint32_t arg_len = 0;
        auto res = line.Read_String(args_buffer + args_buffer_len, Args_Buffer_Size - args_buffer_len - 1, arg_len);

        if (res != ELine_Parser_Error::None)
        {
            fputs(tty, "Error parsing argument: ");
            fputs(tty, res == ELine_Parser_Error::String_Too_Long           ? "String too long"
                       : res == ELine_Parser_Error::Invalid_Escape_Sequence ? "Invalid escape sequence"
                       : res == ELine_Parser_Error::Missing_Closing_Quote   ? "Missing closing quote"
                                                                            : "Unknown error");
            fputs(tty, "\r\n");
            return;
        }

        argv[argc++] = args_buffer + args_buffer_len;
        args_buffer_len += arg_len;
        args_buffer[args_buffer_len++] = '\0'; // null terminate the argument
    }

    if (argc == 0)
        return; // no command to execute

    auto cmd = Find_Command(argv[0]);
    if (cmd == nullptr)
    {
        fputs(tty, "Unknown command: ");
        fputs(tty, argv[0]);
        fputs(tty, "\r\n");
        return;
    }

    cmd->Execute(tty, argc, argv);
}

const ICommand* Find_Command(const char* name)
{
    for (auto& command : sCommands)
    {
        if (Strings_Equal(name, command->Get_Name()))
        {
            return command;
        }
    }

    return nullptr;
}

uint32_t Get_Command_Count()
{
    return sizeof(sCommands) / sizeof(sCommands[0]);
}

const ICommand& Get_Command(uint32_t index)
{
    return *sCommands[index];
}

void ICommand::Print_Usage(uint32_t tty) const
{
    fputs(tty, "Usage: ");
    fputs(tty, Get_Name());
    Print_Args(tty);
    fputs(tty, "\r\n");
}

void ICommand::Print_Args(uint32_t tty) const
{
    auto args = Get_Args();
    if (args)
    {
        for (const TCommand_Arg* arg = args; arg->name != nullptr; ++arg)
        {
            fputs(tty, arg->optional ? " [" : " <");
            fputs(tty, arg->name);
            fputs(tty, arg->optional ? "]" : ">");
        }
    }
}
