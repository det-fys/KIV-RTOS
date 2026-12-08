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

const ICommand* sCommands[] = {
    &sCat_Command,
    &sDisplay_Command,
    &sEcho_Command,
    &sHelp_Command,
    &sReboot_Command,
    &sWait_Pin_Command,
    &sWrite_Command
};

}

void Execute_Line(uint32_t tty, const char* line_str, uint32_t len)
{
    CLine_Parser line(line_str, len);

    auto cmd_str = line.Read_String(len);
    if (cmd_str == nullptr)
        return;

    auto cmd = Find_Command(cmd_str, len);
    if (cmd == nullptr) {
        fputs(tty, "Unknown command: ");
        write(tty, cmd_str, len);
        fputs(tty, "\r\n");
        return;
    }

    cmd->Execute(line, tty);
}

const ICommand* Find_Command(const char* name, uint32_t len)
{
    for (auto& command : sCommands) {
        if (Strings_Equal(name, len, command->Get_Name())) {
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
