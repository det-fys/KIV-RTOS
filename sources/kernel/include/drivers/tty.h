#pragma once

#include <drivers/uart.h>

constexpr int CTTY_BUF_SIZE = 8192;

class CTTY {
private:
	CUART& mUART;
	// spinlock_t mRx_Lock;

	// buffer pro radku
	char mRx_Buf[CTTY_BUF_SIZE];
	uint32_t mBuf_Cursor = 0;
	uint32_t mBuf_Length = 0;

public:
	CTTY(CUART& uart);

	// otevre UART kanal, exkluzivne
	bool Open();
	// uzavre UART kanal, uvolni ho pro ostatni
	void Close();
	// je UART kanal momentalne otevreny?
	bool Is_Opened() const;

	NUART_Char_Length Get_Char_Length();
	void Set_Char_Length(NUART_Char_Length len);

	NUART_Baud_Rate Get_Baud_Rate();
	void Set_Baud_Rate(NUART_Baud_Rate rate);

	void Write(const char* str, unsigned int len);

	int Read_Line(char* str, unsigned int len);

	void Set_Rx_Callback(TUART_Rx_Callback callback, void* userdata = nullptr);
};

extern CTTY sTTY0;
