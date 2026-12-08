#pragma once

#include "commands.hpp"

class CEcho_Command : public ICommand
{
public:
    CEcho_Command();

    void Execute(uint32_t tty, uint32_t argc, const char* const* argv) const override;
    const TCommand_Arg* Get_Args() const override;
};
