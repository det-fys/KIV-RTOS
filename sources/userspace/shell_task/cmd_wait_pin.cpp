#include "cmd_wait_pin.hpp"

#include "utils.hpp"
#include <drivers/gpio.h>
#include <stdfile.h>

CWait_Pin_Command::CWait_Pin_Command() : ICommand("wait_pin", "Wait for a GPIO pin change") {}

void CWait_Pin_Command::Execute(uint32_t tty, uint32_t argc, const char* const* argv) const
{
    if (argc < 2)
    {
        Print_Usage(tty);
        return;
    }

    int pin_number = atoi(argv[1]);

    char filename_buf[32];
    memcpy("DEV:gpio/", filename_buf, 9);
    itoa(pin_number, filename_buf + 9, 10);

    uint32_t pin_file = open(filename_buf, NFile_Open_Mode::Read_Only);
    if (pin_file == Invalid_Handle)
    {
        fputs(tty, "Failed to open GPIO pin file: ");
        fputs(tty, filename_buf);
        fputs(tty, "\r\n");
        return;
    }

    char initial_state;
    if (read(pin_file, &initial_state, 1) != 1)
    {
        fputs(tty, "Failed to read GPIO pin state.\r\n");
        close(pin_file);
        return;
    }

    NGPIO_Interrupt_Type irtype =
        initial_state == '1' ? NGPIO_Interrupt_Type::Falling_Edge : NGPIO_Interrupt_Type::Rising_Edge;
    ioctl(pin_file, NIOCtl_Operation::Enable_Event_Detection, &irtype);

    fputs(tty, "Waiting for GPIO pin ");
    fputs(tty, argv[1]);
    fputs(tty, " to change state...\r\n");

    uint32_t files[] = {tty, pin_file};
    uint32_t wake_file = wait_all(files, 2);

    if (wake_file == tty)
    {
        fputs(tty, "Wait interrupted by user.\r\n");
    }
    else if (wake_file == pin_file)
    {
        fputs(tty, "GPIO pin state changed!\r\n");
    }
    else
    {
        fputs(tty, "Unexpected wake file.\r\n");
    }

    close(pin_file);
    
    
}

const TCommand_Arg* CWait_Pin_Command::Get_Args() const
{
    static const TCommand_Arg args[] = {
        {"pin", false, "GPIO pin number to wait on"},
        {nullptr} // terminator
    };

    return args;
}
