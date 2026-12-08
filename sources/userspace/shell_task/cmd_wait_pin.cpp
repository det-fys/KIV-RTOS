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

    if (pin_number < 0 || pin_number > 53)
    {
        fputs(tty, "Invalid pin number. Must be between 0 and 53.\r\n");
        return;
    }

    char filename_buf[32];
    memcpy("DEV:gpio/", filename_buf, 9);
    itoa(pin_number, filename_buf + 9, sizeof(filename_buf) - 9);

    uint32_t pin_file = open(filename_buf, NFile_Open_Mode::Read_Only);
    if (pin_file < 0)
    {
        fputs(tty, "Failed to open GPIO pin file: ");
        fputs(tty, filename_buf);
        fputs(tty, "\r\n");
        return;
    }

    char state_buf[2];
    int n = read(pin_file, state_buf, sizeof(state_buf));
    if (n < 0)
    {
        fputs(tty, "Failed to read GPIO pin state.\r\n");
        close(pin_file);
        return;
    }

    auto initial_state = state_buf[0] == '1' ? 1 : 0;

    NGPIO_Interrupt_Type irtype =
        initial_state == 1 ? NGPIO_Interrupt_Type::Falling_Edge : NGPIO_Interrupt_Type::Rising_Edge;
    ioctl(pin_file, NIOCtl_Operation::Enable_Event_Detection, &irtype);

    fputs(tty, "Waiting for GPIO pin ");
    fputs(tty, argv[1]);
    fputs(tty, " to change state...\r\n");

    // TODO: ctrl+c handling
    wait(pin_file, 1, Indefinite);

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
