#include "cmd_wait_pin.hpp"

#include <stdfile.h>
#include "utils.hpp"
#include <drivers/gpio.h>

CWait_Pin_Command::CWait_Pin_Command() : ICommand("wait_pin", "Wait for a GPIO pin change") {}

void CWait_Pin_Command::Execute(CLine_Parser &line, uint32_t tty) const
{
    char number_buf[8];
    uint32_t len;
    const char* pin_str = line.Read_String(len);
    if (!pin_str || !Terminate_String(pin_str, len, number_buf, sizeof(number_buf)))
    {
        fputs(tty, "Missing or invalid pin number.\r\n");
        return;
    }

    int pin_number = atoi(number_buf);
    
    if (pin_number < 0 || pin_number > 53) {
        fputs(tty, "Invalid pin number. Must be between 0 and 53.\r\n");
        return;
    }

    char filename_buf[32];
    memcpy("DEV:gpio/", filename_buf, 9);
    itoa(pin_number, filename_buf + 9, sizeof(filename_buf) - 9);

    uint32_t pin_file = open(filename_buf, NFile_Open_Mode::Read_Only);
    if (pin_file < 0) {
        fputs(tty, "Failed to open GPIO pin file: ");
        fputs(tty, filename_buf);
        fputs(tty, "\r\n");
        return;
    }
    
    int n = read(pin_file, number_buf, sizeof(number_buf));
    if (n < 0) {
        fputs(tty, "Failed to read GPIO pin state.\r\n");
        close(pin_file);
        return;
    }

    auto initial_state = number_buf[0] == '1' ? 1 : 0;

    NGPIO_Interrupt_Type irtype = initial_state == 1 ? NGPIO_Interrupt_Type::Falling_Edge : NGPIO_Interrupt_Type::Rising_Edge;
    ioctl(pin_file, NIOCtl_Operation::Enable_Event_Detection, &irtype);

    fputs(tty, "Waiting for GPIO pin ");
    write(tty, pin_str, len);
    fputs(tty, " to change state...\r\n");

    wait(pin_file, 1, Indefinite);

    close(pin_file);
}

const TCommand_Arg *CWait_Pin_Command::Get_Args() const
{
    static const TCommand_Arg args[] = {
        { "pin_number", false, "GPIO pin number to wait on" },
        { nullptr } // terminator
    };

    return args;
}
