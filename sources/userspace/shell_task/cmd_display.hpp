#pragma once

#include "commands.hpp"

class CDisplay_Command : public ICommand
{
public:
    CDisplay_Command();

    void Execute(uint32_t tty, uint32_t argc, const char* const* argv) const override;
    const TCommand_Arg* Get_Args() const override;
};
