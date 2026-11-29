#include <drivers/tty.h>
#include <stdstring.h>

CTTY sTTY0(sUART0);

CTTY::CTTY(CUART& uart) : mUART(uart) {
}

bool CTTY::Open() {
	return mUART.Open();
}

void CTTY::Close() {
	mUART.Close();
}

bool CTTY::Is_Opened() const {
	return mUART.Is_Opened();
}

NUART_Char_Length CTTY::Get_Char_Length() {
	return mUART.Get_Char_Length();
}

void CTTY::Set_Char_Length(NUART_Char_Length len) {
	mUART.Set_Char_Length(len);
}

NUART_Baud_Rate CTTY::Get_Baud_Rate() {
	return mUART.Get_Baud_Rate();
}

void CTTY::Set_Baud_Rate(NUART_Baud_Rate rate) {
	mUART.Set_Baud_Rate(rate);
}

void CTTY::Write(const char* str, unsigned int len) {
	mUART.Write(str, len);
}

static char hex(unsigned int num) {
	if (num < 10) {
		return '0' + num;
	} else {
		return 'A' + (num - 10);
	}
}

int CTTY::Read_Line(char* str, unsigned int len) {
	// SpinlockGuard guard(&mRx_Lock);

	while (true) {
		// TODO co když se sem vrátíme jenom se zvětšeným bufferem a tim pádem nemusíme číst další znak
		char next;
		int ret = mUART.Read(&next, 1);
		if (ret <= 0) {
			return -1;
		}

		for (int i = 0; i < ret; i++) {
			if (mBuf_Length == CTTY_BUF_SIZE) {
				// buffer je plny, preskocime znak
				continue;
			}

			// konec radky
			if (next == '\n' || next == '\r') {
				mRx_Buf[mBuf_Cursor] = '\0';
				auto length = mBuf_Length;

				if (length > len) {
					return -2;
				}

				memcpy(mRx_Buf, str, length + 1); // +1 kvuli '\0'

				// "vycisteni" bufferu
				mBuf_Cursor = 0;
				mBuf_Length = 0;

				return length;
			}

			if (mBuf_Cursor != mBuf_Length) {
				// posunuti znaku v bufferu doprava
				for (int j = mBuf_Length; j > mBuf_Cursor; j--) {
					mRx_Buf[j] = mRx_Buf[j - 1];
				}
			}
			mRx_Buf[mBuf_Cursor++] = next;
			mBuf_Length++;

			// echo znaku pro uzivatele
			mUART.Write(next);
		}
	}
}

void CTTY::Set_Rx_Callback(TUART_Rx_Callback callback, void* userdata) {
	mUART.Set_Rx_Callback(callback, userdata);
}
