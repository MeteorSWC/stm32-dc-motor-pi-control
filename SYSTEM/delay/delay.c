#include "delay.h"

static u32 s_ticks_per_us = 9U;
static u32 s_ticks_per_ms = 9000U;

/* Configure SysTick to use HCLK / 8 as busy-wait delay timebase */
void delay_init(void)
{
    SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);
    s_ticks_per_us = SystemCoreClock / 8000000U;
    if (s_ticks_per_us == 0U)
    {
        s_ticks_per_us = 1U;
    }
    s_ticks_per_ms = s_ticks_per_us * 1000U;
}

static void delay_systick_ticks(u32 ticks)
{
    u32 ctrl;

    if (ticks == 0U)
    {
        return;
    }
    if (ticks > 0x00FFFFFFU)
    {
        ticks = 0x00FFFFFFU;
    }

    SysTick->LOAD = ticks - 1U;
    SysTick->VAL  = 0U;
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;

    do
    {
        ctrl = SysTick->CTRL;
    } while ((ctrl & SysTick_CTRL_ENABLE_Msk) && !(ctrl & SysTick_CTRL_COUNTFLAG_Msk));

    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
    SysTick->VAL   = 0U;
}

void delay_us(u32 nus)
{
    const u32 max_us_per_step = 0x00FFFFFFU / s_ticks_per_us;
    while (nus > 0U)
    {
        u32 step = (nus > max_us_per_step) ? max_us_per_step : nus;
        delay_systick_ticks(step * s_ticks_per_us);
        nus -= step;
    }
}

void delay_ms(u16 nms)
{
    const u16 max_ms_per_step = (u16)(0x00FFFFFFU / s_ticks_per_ms);
    while (nms > 0U)
    {
        u16 step = (nms > max_ms_per_step) ? max_ms_per_step : nms;
        delay_systick_ticks((u32)step * s_ticks_per_ms);
        nms -= step;
    }
}