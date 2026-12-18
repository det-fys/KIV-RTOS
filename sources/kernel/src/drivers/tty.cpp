#include <drivers/tty.h>
#include <stdstring.h>

CTTY sTTY0(sUART0);

CTTY::CTTY(CUART& uart) : mUART(uart) {
}

bool CTTY::Open() {
	if (!mUART.Open()) {
		return false;
	}

	// pro ucely TTY vzdy neblokujici mod
	mUART.Set_Blocking_State(NUART_Blocking_State::Non_Blocking);
	return true;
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

int CTTY::Read_Line(char* str, unsigned int len) {
	if (len > CTTY_BUF_SIZE) {
		len = CTTY_BUF_SIZE;
	}

	while (true) {
		char next;
		int ret = mUART.Read_Or_Wait(&next, 1, nullptr);
		if (ret <= 0) {
			return -1;
		}

		if (Handle_Char(next, len)) {
			const auto length = mBuf_Length;

			Send_And_Clear(str);

			return length;
		}
	}
}

bool CTTY::Read_CtrlC() {
	while (true) {
		char next;
		int ret = mUART.Read_Or_Wait(&next, 1, nullptr);
		if (ret <= 0) {
			return false;
		}

		if (next == '\x03') { // Ctrl+C
			return true;
		}
	}
}

void CTTY::Wait_For_Event(IFile* file) {
	mUART.Wait_For_Event(file);
}

bool CTTY::Handle_Char(char c, unsigned int len) {
	switch (mState) {
		case EState::Normal: {
			const auto special_result = Handle_Special_Char(c);
			if (special_result == ESpecial_Char_Result::Finished_Line) {
				return true;
			}
			if (special_result == ESpecial_Char_Result::Handled) {
				break;
			}

			if (mBuf_Length >= len - 1) {
				// buffer je plny
				mUART.Write("\x07"); // bell
				break;
			}

			// nacitame pouze tisknutelne znaky, ostatni ignorujeme (UTF-8 ani jine rozsireni zakladni ASCII neuznavame)
			if (c < 0x20 || c > 0x7E) {
				mUART.Write("\x07"); // bell
				break;
			}

			if (mBuf_Cursor != mBuf_Length) {
				// posunuti znaku v bufferu doprava
				for (int j = mBuf_Length; j > mBuf_Cursor; j--) {
					mBuf[j] = mBuf[j - 1];
				}

				// echo posunuti zbytku radky
				mUART.Write("\x1b[@");
			}
			mBuf[mBuf_Cursor++] = c;
			mBuf_Length++;

			// echo znaku pro uzivatele
			mUART.Write(c);
			break;
		}
		case EState::Esc:
			if (c == '[') {
				mState = EState::Csi;
			} else if (c == 'O') {
				mState = EState::Ss3;
			} else {
				// alt + znak, ignorujeme
				mState = EState::Normal;
			}
			break;
		case EState::Ss3:
			switch (c) {
				case 'C':
					Arrow_Right();
					break;
				case 'D':
					Arrow_Left();
					break;
			}
			mState = EState::Normal;
			break;
		case EState::Csi:
			// CSI parametry
			if (c >= 0x20 && c <= 0x3F) {
				if (mSpecial_Buf_Cursor == CTTY_SPECIAL_BUF_SIZE) {
					// buffer pro CSI parametry je plny, ignorujeme dalsi znaky
					mState = EState::Discard_Csi;
					break;
				}
				mSpecial_Buf[mSpecial_Buf_Cursor++] = c;
				break;
			}

			if (c < 0x40 || c > 0x7e) {
				// neplatny znak CSI sekvence, ignorujeme
				mState = EState::Normal;
				break;
			}

			if (mSpecial_Buf_Cursor == 0) {
				switch (c) {
					case 'C':
						Arrow_Right();
						break;
					case 'D':
						Arrow_Left();
						break;
					case 'H':
						Home();
						break;
					case 'F':
						End();
						break;
				}
			} else {
				if (c == '~' && mSpecial_Buf_Cursor == 1) {
					if (mSpecial_Buf[0] == '3') {
						// Delete
						if (mBuf_Cursor < mBuf_Length) {
							for (int i = mBuf_Cursor; i < mBuf_Length; i++) {
								mBuf[i] = mBuf[i + 1];
							}
							mBuf_Length--;

							// echo mazani pro uzivatele
							mUART.Write("\x1b[P");
						}
					} else if (mSpecial_Buf[0] == '1') {
						// Home
						Home();
					} else if (mSpecial_Buf[0] == '4') {
						// End
						End();
					}
				}

				mSpecial_Buf_Cursor = 0;
			}
			mState = EState::Normal;
			break;
		case EState::Discard_Csi:
			if (c >= 0x40 && c <= 0x7e) // Posledni znak CSI sekvence
				mState = EState::Normal;
			break;
	}

	return false;
}

void CTTY::Send_And_Clear(char* str) {
	memcpy(mBuf, str, mBuf_Length);

	// "vycisteni" bufferu
	mBuf_Cursor = 0;
	mBuf_Length = 0;
	mBuf[mBuf_Length] = '\0';
}

CTTY::ESpecial_Char_Result CTTY::Handle_Special_Char(char c) {
	// Zacatek escape sekvence
	if (c == '\x1B') {
		mState = EState::Esc;
		return ESpecial_Char_Result::Handled;
	}

	// Backspace
	if (c == '\b' || c == '\x7F') {
		if (mBuf_Cursor == 0) {
			return ESpecial_Char_Result::Handled;
		}

		for (int i = mBuf_Cursor; i < mBuf_Length; i++) {
			mBuf[i - 1] = mBuf[i];
		}
		mBuf_Cursor--;
		mBuf_Length--;

		// echo mazani pro uzivatele
		mUART.Write("\b\x1b[P");
		return ESpecial_Char_Result::Handled;
	}

	// konec radky
	if (c == '\r' || c == '\n') {
		mUART.Write("\r\n");
		mBuf[mBuf_Length++] = '\0';
		return ESpecial_Char_Result::Finished_Line;
	}

	// Ctrl+C
	if (c == '\x03') {
		mUART.Write("\r\n");
		mBuf_Cursor = 0;
		mBuf_Length = 0;
		return ESpecial_Char_Result::Finished_Line;
	}

	return ESpecial_Char_Result::Not_Handled;
}

void CTTY::Arrow_Left() {
	if (mBuf_Cursor > 0) {
		mBuf_Cursor--;
		mUART.Write("\b");
	}
}

void CTTY::Arrow_Right() {
	if (mBuf_Cursor < mBuf_Length) {
		mBuf_Cursor++;
		mUART.Write("\x1B[C");
	}
}

void CTTY::Home() {
	if (mBuf_Cursor == 0) {
		return;
	}

	// Zacatek ridici sekvence pro presun kurzoru o x znaku doleva
	mUART.Write("\x1B[");

	// Pocet znaku
	char buf[6];
	itoa(mBuf_Cursor, buf, 10);
	mUART.Write(buf);

	// Konec ridici sekvence
	mUART.Write('D');

	mBuf_Cursor = 0;
}

void CTTY::End() {
	if (mBuf_Cursor == mBuf_Length) {
		return;
	}

	// Zacatek ridici sekvence pro presun kurzoru o x znaku doprava
	mUART.Write("\x1B[");

	// Pocet znaku
	char buf[6];
	itoa(mBuf_Length - mBuf_Cursor, buf, 10);
	mUART.Write(buf);

	// Konec ridici sekvence
	mUART.Write('C');

	mBuf_Cursor = mBuf_Length;
}
