#include <drivers/wdt.h>

// https://github.com/torvalds/linux/blob/master/drivers/watchdog/bcm2835_wdt.c
constexpr uint32_t PM_PASSWORD = 0x5A000000;
constexpr uint32_t PM_RSTC_WRCFG_CLR = 0xFFFFFFCF;
constexpr uint32_t PM_RSTC_WRCFG_FULL_RESET = 0x00000020;

CWDT sWDT(hal::WDT_Base);

CWDT::CWDT(uint32_t wdt_base)
    : mWDT_Reg(reinterpret_cast<uint32_t*>(wdt_base)) {
    //
}

void CWDT::Reset()
{
    // nastaveni WDT registru pro reset
    Set_Register(hal::WDT_Reg::WDOG, PM_PASSWORD | 10);

    uint32_t rstc = Get_Register(hal::WDT_Reg::RSTC);
    rstc &= PM_RSTC_WRCFG_CLR;
    rstc |= PM_RSTC_WRCFG_FULL_RESET;
    Set_Register(hal::WDT_Reg::RSTC, PM_PASSWORD | rstc);

    while (true)
        ;
}

void CWDT::Set_Register(hal::WDT_Reg reg_idx, uint32_t value)
{
    mWDT_Reg[static_cast<uint32_t>(reg_idx)] = value;
}

uint32_t CWDT::Get_Register(hal::WDT_Reg reg_idx)
{
    return mWDT_Reg[static_cast<uint32_t>(reg_idx)];
}
