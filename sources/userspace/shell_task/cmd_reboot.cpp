#include "cmd_reboot.hpp"

#include <stdfile.h>
#include "utils.hpp"

CReboot_Command::CReboot_Command() : ICommand("reboot", "Reboot the system") {}

void CReboot_Command::Execute(CLine_Parser &line, uint32_t tty) const
{
    fputs(tty, "Rebooting the system...\r\n");
    sleep(100, Indefinite);
    reset();
}