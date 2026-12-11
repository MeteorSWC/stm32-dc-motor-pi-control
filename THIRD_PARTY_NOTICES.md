# Third-Party Licenses & Attributions

Original application code and clean-room implementations (`USER/main.c`, closed-loop/open-loop PI control and 16-bit encoder wrap-around accumulation in `USER/stm32f10x_it.c`, `SYSTEM/usart/usart2.*`, `SYSTEM/delay/`, `SYSTEM/sys/`, `HARDWARE/LED/`, and author extensions such as `PWM_SetPercent()`) are licensed under the MIT License (see `LICENSE`).

Third-party vendor and starter-template components retained for compilation:
1. **STM32F10x Standard Peripheral Library** (`STM32F10x_FWLib/`, `USER/stm32f10x*.h`, `USER/system_stm32f10x.*`, and the ST ISR template header in `USER/stm32f10x_it.c`)
   - Copyright (c) STMicroelectronics
2. **ARM Cortex-M3 CMSIS Core** (`CORE/`)
   - Copyright (c) ARM Limited / STMicroelectronics
3. **Undergraduate Motion Control Course Starter Template** (`HARDWARE/ENCODER/encoder.*`, `HARDWARE/Motor/motor.*`, `HARDWARE/tmr/tmr.*`)
   - Notes: Base TIM/GPIO peripheral initialization boilerplate adapted from the undergraduate Motion Control course starter project (modified by the author for safe zero-output motor startup, non-resetting `Read_Encoder()`, and the `PWM_SetPercent()` helper).
   - Terms: Retained with original course-template attribution; not re-licensed under the MIT License.