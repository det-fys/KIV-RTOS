#pragma once

#include "commands.hpp"

class CReboot_Command : public ICommand {
public:
    CReboot_Command();

    void Execute(CLine_Parser& line, uint32_t tty) const override;
};
