#include "cmd_help.hpp"

#include "utils.hpp"
#include <stdfile.h>

namespace
{

void Print_General_Help(uint32_t tty)
{
    fputs(tty, "Available commands:\r\n");
    uint32_t num_commands = Get_Command_Count();
    for (uint32_t i = 0; i < num_commands; i++)
    {
        const auto& command = Get_Command(i);

        fputs(tty, "  ");
        fputs(tty, command.Get_Name());
        fputs(tty, " - ");
        fputs(tty, command.Get_Desc());
        fputs(tty, "\r\n");
    }

    fputs(tty, "Use \"help <command>\" to get more info about a specific command.\r\n");
}

void Print_Command_Help(uint32_t tty, const char* cmd_name)
{
    const ICommand* command = Find_Command(cmd_name);
    if (command == nullptr)
    {
        fputs(tty, "Unknown command: ");
        fputs(tty, cmd_name);
        fputs(tty, "\r\n");
        return;
    }

    // command name, args & desc
    fputs(tty, command->Get_Name());
    command->Print_Args(tty);
    fputs(tty, "\r\n  ");
    fputs(tty, command->Get_Desc());
    fputs(tty, "\r\n");

    const TCommand_Arg* args = command->Get_Args();

    // count args
    uint32_t arg_count = 0;
    while (args && args[arg_count].name)
        ++arg_count;

    if (arg_count == 0)
        return;

    // args description
    for (uint32_t i = 0; i < arg_count; ++i)
    {
        const TCommand_Arg& arg = args[i];
        fputs(tty, "  ");
        fputs(tty, arg.name);
        if (arg.optional)
        {
            fputs(tty, " (optional)");
        }
        fputs(tty, " - ");
        fputs(tty, arg.desc);
        fputs(tty, "\r\n");
    }
}

} // namespace

CHelp_Command::CHelp_Command() : ICommand("help", "Show help message") {}

void CHelp_Command::Execute(uint32_t tty, uint32_t argc, const char* const* argv) const
{
    if (argc <= 1)
        Print_General_Help(tty);
    else
        Print_Command_Help(tty, argv[1]);
}

const TCommand_Arg* CHelp_Command::Get_Args() const
{
    static const TCommand_Arg args[] = {
        {"command", true, "Command to show help for"},
        {nullptr} // terminator
    };

    return args;
}
