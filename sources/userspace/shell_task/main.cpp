#include <stdfile.h>
#include <stdmutex.h>
#include <stdstring.h>

#include <drivers/bridges/uart_defs.h>

/**
 * Shell task
 *
 * Umožňuje interaktivní práci s systémem přes UART
 **/

static void fputs(uint32_t file, const char* string) {
	write(file, string, strlen(string));
}

int main() {
	uint32_t uart_file = open("DEV:tty/0", NFile_Open_Mode::Read_Write);

	TUART_IOCtl_Params params;
	params.baud_rate = NUART_Baud_Rate::BR_115200;
	params.char_length = NUART_Char_Length::Char_8;
	params.blocking_state = NUART_Blocking_State::Blocking;
	ioctl(uart_file, NIOCtl_Operation::Set_Params, &params);

	fputs(uart_file, "Shell task starting!");

	char buf[1024];
	bzero(buf, 1024);

	auto ledka = open("DEV:gpio/47", NFile_Open_Mode::Write_Only);

	auto on = false;
	while (true) {
		read(uart_file, buf, sizeof(buf));
		write(ledka, on ? "1" : "0", 1);
		write(uart_file, "\r\n>", 3);
		on = !on;
	}

	return 0;
}
