#pragma once

#include "commands.hpp"

class CWait_Pin_Command : public ICommand {
public:
    CWait_Pin_Command();

    void Execute(CLine_Parser& line, uint32_t tty) const override;
    const TCommand_Arg* Get_Args() const override;
};
