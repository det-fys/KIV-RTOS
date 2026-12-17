#pragma once

#include <drivers/uart.h>

constexpr int CTTY_BUF_SIZE = 8192;
constexpr int CTTY_SPECIAL_BUF_SIZE = 2;

class CTTY {
private:
	enum class EState {
		Normal,
		Esc,
		Csi,
		Ss3,
		Discard_Csi,
	};

	enum class ESpecial_Char_Result {
		Not_Handled,
		Handled,
		Finished_Line,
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
	bool Read_CtrlC();

	void Set_Rx_Callback(TUART_Rx_Callback callback, void* userdata = nullptr);

private:
	void Send_And_Clear(char* str);

	// zpracuje znak, vraci true, kdyz je radka pripravena k odeslani, jinak false
	bool Handle_Char(char c, unsigned int len);

	// zpracuje specialni znak, vraci true, pokud byl znak zpracovan, jinak false
	ESpecial_Char_Result Handle_Special_Char(char c);

	void Arrow_Left();
	void Arrow_Right();
	void Home();
	void End();
};

extern CTTY sTTY0;
