#pragma once

#include <hal/intdef.h>
#include "line_parser.hpp"

struct TCommand_Arg {
    const char* name = nullptr;
    bool optional = false;
    const char* desc = nullptr;
};

class ICommand {
public:
    ICommand(const char* name, const char* desc) : mName(name), mDesc(desc) {}

    virtual void Execute(uint32_t tty, uint32_t argc, const char* const* argv) const = 0;
    virtual const TCommand_Arg* Get_Args() const { return nullptr; }

    const char* Get_Name() const { return mName; }
    const char* Get_Desc() const { return mDesc; }

    void Print_Usage(uint32_t tty) const;
    void Print_Args(uint32_t tty) const;

private:
    const char* mName;
    const char* mDesc;
};

void Execute_Line(uint32_t tty, const char* line_str, uint32_t len);

const ICommand* Find_Command(const char* name);

uint32_t Get_Command_Count();
const ICommand& Get_Command(uint32_t index);
