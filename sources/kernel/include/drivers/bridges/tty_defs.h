#pragma once

#include "uart_defs.h"

// parametry TTY pro prenos skrz IOCTL rozhrani
struct TTTY_IOCtl_Params {
    NUART_Char_Length char_length;
    NUART_Baud_Rate baud_rate;
};
