#pragma once

#include <drivers/uart.h>

constexpr int CTTY_BUF_SIZE = 8192;
constexpr int CTTY_SPECIAL_BUF_SIZE = 16;

class CTTY {
private:
	enum class EState {
		Normal,
		Esc,
		Csi,
		Ss3,
		Discard_Csi,
	};

	CUART& mUART;

	EState mState = EState::Normal;

	// buffer pro radku
	char mBuf[CTTY_BUF_SIZE];
	uint32_t mBuf_Cursor = 0;
	uint32_t mBuf_Length = 0;

	// buffer pro escape sekvence
	char mSpecial_Buf[CTTY_SPECIAL_BUF_SIZE];
	uint32_t mSpecial_Buf_Cursor = 0;

	// indikuje, zda je radka priprava k precteni
	// pouziva se v Read_Line, kdyz dojde cela radka, ale volajici mel maly buffer
	bool mLine_Ready = false;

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

private:
	void Send_And_Clear(char* str);

	void Handle_Char(char c);

	// zpracuje specialni znak, vraci true, pokud byl znak zpracovan, jinak false
	bool Handle_Special_Char(char c);

	void Arrow_Left();
	void Arrow_Right();
	void Home();
	void End();
};

extern CTTY sTTY0;
