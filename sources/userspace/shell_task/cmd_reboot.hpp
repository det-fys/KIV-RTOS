#pragma once

#include "commands.hpp"

class CReboot_Command : public ICommand
{
public:
    CReboot_Command();

    void Execute(uint32_t tty, uint32_t argc, const char* const* argv) const override;
};
