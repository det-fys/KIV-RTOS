#pragma once

#include "commands.hpp"

#include <oled.h>

class CDisplay_Command : public ICommand
{
public:
    CDisplay_Command();

    void Execute(uint32_t tty, uint32_t argc, const char* const* argv) override;
    const TCommand_Arg* Get_Args() const override;

private:
    COLED_Display mDisplay;

    void Open_Display(uint32_t tty);
    void Close_Display(uint32_t tty);
    void Write_Display(uint32_t tty, const char* text);
};
