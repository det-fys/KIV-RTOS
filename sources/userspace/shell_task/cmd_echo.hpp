#pragma once

#include "commands.hpp"

class CEcho_Command : public ICommand {
public:
    CEcho_Command();

    void Execute(CLine_Parser& line, uint32_t tty) const override;
    const TCommand_Arg* Get_Args() const override;
};
