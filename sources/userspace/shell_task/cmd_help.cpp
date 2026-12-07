#include "cmd_help.hpp"

#include <stdfile.h>
#include "utils.hpp"

CHelp_Command::CHelp_Command() : ICommand("help", "Show help message") {}

void CHelp_Command::Execute(CLine_Parser &line, uint32_t tty) const
{
    // TODO: split
    uint32_t len;
    const char* cmd_str = line.Read_String(len);
    if (cmd_str) {
        // show help for specific command
        auto cmd = Find_Command(cmd_str, len);
        if (!cmd) {
            fputs(tty, "Unknown command: ");
            write(tty, cmd_str, len);
            fputs(tty, "\r\n");
            return;
        }

        fputs(tty, cmd->Get_Name());

        // list arguments
        const TCommand_Arg* args = cmd->Get_Args();
        uint32_t arg_idx = 0;

        if (args)
        {
            for (; args[arg_idx].name; ++arg_idx) {
                const TCommand_Arg& arg = args[arg_idx];
                fputs(tty, arg.optional ? " [" : " <");
                fputs(tty, arg.name);
                fputs(tty, arg.optional ? "]" : ">");
            }

        }

        fputs(tty, "\r\n");
        
        if (arg_idx > 0) {
            fputs(tty, "where");

            for (arg_idx = 0; args[arg_idx].name; ++arg_idx) {
                const TCommand_Arg& arg = args[arg_idx];
                if (!arg.name)
                    break;

                fputs(tty, "\r\n  ");
                fputs(tty, arg.name);
                if (arg.optional) {
                    fputs(tty, " (optional)");
                }
                fputs(tty, " - ");
                fputs(tty, arg.desc);
            }
        }

        fputs(tty, "\r\n");
    }
    else {
        // show general help
        fputs(tty, "Available commands:\r\n");
        uint32_t num_commands = Get_Command_Count();
        for (uint32_t i = 0; i < num_commands; i++) {
            const auto& command = Get_Command(i);

            fputs(tty, "  ");
            fputs(tty, command.Get_Name());
            fputs(tty, " - ");
            fputs(tty, command.Get_Desc());
            fputs(tty, "\r\n");
        }
    }
}

const TCommand_Arg* CHelp_Command::Get_Args() const
{
    static const TCommand_Arg args[] = {
        { "command", true, "Command to show help for" },
        { nullptr } // terminator
    };

    return args;
}
