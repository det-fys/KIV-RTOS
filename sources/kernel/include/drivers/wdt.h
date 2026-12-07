#pragma once

#include <hal/intdef.h>
#include <hal/peripherals.h>

// handler pro Watchdog Timer
class CWDT {
    private:
        // bazova adresa WDT registru
        volatile uint32_t* const mWDT_Reg;

    public:
        CWDT(uint32_t wdt_base);

        void Reset();

        // nastavi WDT registr
        void Set_Register(hal::WDT_Reg reg_idx, uint32_t value);
        // precte WDT registr
        uint32_t Get_Register(hal::WDT_Reg reg_idx);
};

extern CWDT sWDT;
