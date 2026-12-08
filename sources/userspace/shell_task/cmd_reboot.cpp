#include "cmd_reboot.hpp"

#include "utils.hpp"
#include <stdfile.h>

CReboot_Command::CReboot_Command() : ICommand("reboot", "Reboot the system") {}

void CReboot_Command::Execute(uint32_t tty, uint32_t argc, const char* const* argv) const
{
    fputs(tty, "Rebooting the system...\r\n");
    sleep(100, Indefinite);
    reset();
}