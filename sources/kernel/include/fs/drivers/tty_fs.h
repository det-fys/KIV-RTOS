#pragma once

#include <drivers/bridges/tty_defs.h>
#include <drivers/tty.h>
#include <fs/filesystem.h>
#include <hal/peripherals.h>
#include <memory/kernel_heap.h>
#include <stdstring.h>

// virtualni TTY soubor
class CTTY_File final : public IFile {
private:
	CTTY& mTTY;

public:
	CTTY_File(CTTY& tty) : IFile(NFile_Type_Major::Character), mTTY(tty) {
		//
	}

	~CTTY_File() {
	}

	virtual uint32_t Read(char* buffer, uint32_t num) override {
		if (num > 0 && buffer != nullptr) {
			while (true) {
				auto len = mTTY.Read_Line(buffer, num);
				if (len >= 0) {
					return len;
				}
				if (len == -1) {
					// radka neni hotova, jdeme spat
					Block();
					// zkusime to znovu
				}
			}
		}

		return 0;
	}

	virtual void Wait_Enqueue_Current() override {
		IFile::Wait_Enqueue_Current();
		mTTY.Set_Rx_Callback(&Rx_Callback, this);
	}

	virtual bool Wait_Dequeue_Process(uint32_t pid) override {
		mTTY.Set_Rx_Callback(nullptr);
		return IFile::Wait_Dequeue_Process(pid);
	}

	virtual bool Wait_All_Acquire(uint32_t count) override {
		if (mTTY.Read_CtrlC()) {
			return true;
		}

		Wait_Enqueue_Current();
		return false;
	}

	virtual bool Wait(uint32_t count) override {
		while (true)
		{
			if (mTTY.Read_CtrlC())
				return true;

			Block();
		}
	}

	void Block() {
		Wait_Enqueue_Current();

		// zablokujeme, probudi nas az notify
		sProcessMgr.Block_Current_Process();
		mTTY.Set_Rx_Callback(nullptr);
	}

	static void Rx_Callback(void* userdata) {
		CTTY_File* file = static_cast<CTTY_File*>(userdata);
		file->Notify(1);
	}

	virtual uint32_t Write(const char* buffer, uint32_t num) override {
		if (num > 0 && buffer != nullptr) {
			mTTY.Write(buffer, num);
			return num;
		}

		return 0;
	}

	virtual bool Close() override {
		mTTY.Close();

		return IFile::Close();
	}

	virtual bool IOCtl(NIOCtl_Operation dir, void* ctlptr) override {
		// proces chce ziskat parametry - naformatujeme mu je do jim dodane
		// struktury (v jeho adr. prostoru)
		if (dir == NIOCtl_Operation::Get_Params) {
			TTTY_IOCtl_Params* params = reinterpret_cast<TTTY_IOCtl_Params*>(ctlptr);
			params->baud_rate = mTTY.Get_Baud_Rate();
			params->char_length = mTTY.Get_Char_Length();
			return true;
		}
		// proces chce nastavit parametry
		else if (dir == NIOCtl_Operation::Set_Params) {
			TTTY_IOCtl_Params* params = reinterpret_cast<TTTY_IOCtl_Params*>(ctlptr);
			mTTY.Set_Baud_Rate(params->baud_rate);
			mTTY.Set_Char_Length(params->char_length);
			return true;
		}

		return false;
	}
};

class CTTY_FS_Driver : public IFilesystem_Driver {
public:
	virtual void On_Register() override {
		//
	}

	virtual IFile* Open_File(const char* path, NFile_Open_Mode mode) override {
		// jedina slozka path - kanal TTY

		int channel = atoi(path);
		if (channel != 0) { // mame jen jeden kanal
			return nullptr;
		}

		if (!sTTY0.Open()) {
			return nullptr;
		}

		CTTY_File* f = new CTTY_File(sTTY0);

		return f;
	}
};

CTTY_FS_Driver fsTTY_FS_Driver;
