#include <stdstring.h>
#include <stdfile.h>
#include <stdmutex.h>

#include <drivers/bridges/tty_defs.h>

#include "commands.hpp"
#include "utils.hpp"

/**
 * Shell task
 * 
 * Umožňuje interaktivní práci s systémem přes UART
 **/

int main(int argc, char** argv) {
    uint32_t uart_file = open("DEV:tty/0", NFile_Open_Mode::Read_Write);

    TTTY_IOCtl_Params params{};
    params.baud_rate = NUART_Baud_Rate::BR_115200;
    params.char_length = NUART_Char_Length::Char_8;
    ioctl(uart_file, NIOCtl_Operation::Set_Params, &params);

    sleep(1000, Indefinite);
    fputs(uart_file, "shell starting!");

    // char buf[16];
    // bzero(buf, 16);

    char line[128];
    // uint32_t line_pos = 0;

    while (true) {
        auto n = read(uart_file, line, sizeof(line));
        
        if (n == 0)
            continue;

        Execute_Line(uart_file, line, n);

        // for (uint32_t i = 0; i < n; i++)
        // {
        //     char c = buf[i];

        //     // backspace
        //     if (c == 0x08 || c == 0x7F) {
        //         if (line_pos > 0) {
        //             line_pos--;
        //             line[line_pos] = '\0';
        //             fputs(uart_file, "\b \b");
        //         }
            
        //     }
        //     else if (c == '\r' || c == '\n') { // enter
        //        fputs(uart_file, "\r\n");
        //         line[line_pos] = '\0';

        //         if (line_pos > 0) {
        //             Execute_Command(uart_file, line, line_pos);
        //         }

        //         line_pos = 0;
        //         bzero(line, sizeof(line));
        //     }
        //     else {
        //         if (line_pos < sizeof(line) - 1) {
        //             line[line_pos++] = c;
        //             write(uart_file, &c, 1); // echo
        //         }
        //     }
        // }
    
    }

    return 0;
}
