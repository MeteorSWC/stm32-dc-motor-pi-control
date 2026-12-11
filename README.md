# STM32 DC Motor Closed-Loop PI Speed Controller

An embedded motion-control firmware for **STM32F103** implementing both **open-loop** and **closed-loop PI speed control** of a DC geared motor with quadrature encoder feedback, 20 kHz hardware PWM drive, and an interactive UART command-line interface (CLI) for real-time speed ramping and online gain tuning.

---

## Key Features

- **20 kHz Hardware PWM (`TIM3`)**: Configured at `PSC = 0`, `ARR = 3599` on 72 MHz system clock (`50 µs` period) with `TIM3` partial remap to `PB4` / `PB5`.
- **4× Quadrature Encoder Decoding (`TIM2`)**: Hardware encoder interface (`TI12`, 16-bit full-range counting) with signed 16-bit counter wrap-around handling accumulated over a **10 ms control period** (200 × 50 µs ISR ticks).
- **Decoupled Direction & PI Control**:
  - H-bridge direction pins (`PB12–PB15`) are driven strictly from the target speed sign to prevent chatter during zero-crossings or reversals.
  - Incremental PI controller with integral clamping (`±1,000,000`) and output saturation (`±500` step / `0–3599` PWM CCR).
  - Soft speed ramping (`±1%` per 10 ms) to reduce mechanical/current spikes during target transitions.
- **Interactive UART2 CLI (`115200 bps`)**: Interrupt-driven ring-buffer receiver (`SYSTEM/usart/usart2.c`) with retargeted `printf` / `scanf` for runtime parameter tuning and telemetry streaming.

---

## Hardware Pinout

| Peripheral | Pin(s) | Description |
| :--- | :--- | :--- |
| **TIM2 (Encoder)** | PA0 (`CH1`), PA1 (`CH2`) | Quadrature Encoder A/B input (`TIM4` PB6/PB7 also supported) |
| **TIM3 (PWM)** | PB4 (`CH1`), PB5 (`CH2`) | 20 kHz PWM output (partial remap, JTAG disabled) |
| **H-Bridge Direction** | PB13 (`motor1_L`), PB14 (`motor1_R`), PB12 (`motor2_L`), PB15 (`motor2_R`) | Motor direction control GPIO |
| **USART2 (CLI / RS485 DE)** | PA2 (`TX`), PA3 (`RX`), PA4 (`DE/RE`) | Serial CLI at `115200 8N1` |
| **Status LED** | PC13 | On-board status indicator |

---

## UART CLI Commands (`115200 8N1`)

| Command | Example | Description |
| :--- | :--- | :--- |
| `speed <val>` | `speed 50` / `speed -30` | Set target speed percentage (`-100` to `100`, ramped smoothly) |
| `status` | `status` | Print current control mode, target speed, `Kp`, and `Ki` |
| `open` | `open` | Switch to Open-Loop PWM control mode |
| `closed` | `closed` | Switch to Closed-Loop PI speed control mode |
| `Kp <val>` | `Kp 2` | Update proportional gain `Kp` online |
| `Ki <val>` | `Ki 0.001` | Update integral gain `Ki` online |
| `debug` | `debug` | Toggle live 10 ms control telemetry output (`Target`, `Pulses`, `Error`, `PWM`) |
| `encoder` | `encoder` | Enter raw encoder counter diagnostics mode |

---

## Repository Structure

```text
stm32-dc-motor-pi-control/
├── USER/                       # main.c (CLI), stm32f10x_it.c (50us/10ms PI ISR), Keil & EIDE project
├── HARDWARE/
│   ├── ENCODER/                # TIM2 / TIM4 quadrature encoder initialization
│   ├── Motor/                  # H-bridge GPIO direction control
│   ├── tmr/                    # TIM3 20 kHz PWM + update interrupt configuration
│   └── LED/                    # PC13 status LED driver
├── SYSTEM/
│   ├── delay/                  # Clean Cortex-M3 SysTick microsecond/millisecond delay
│   ├── sys/                    # Clean Cortex-M3 Bit-Band GPIO macros & IRQ helpers
│   └── usart/                  # Interrupt ring-buffer USART2 driver & stdio retargeting
├── CORE/                       # ARM Cortex-M3 CMSIS core & startup assembly
├── STM32F10x_FWLib/            # ST STM32F10x Standard Peripheral Library
├── LICENSE
├── THIRD_PARTY_NOTICES.md
└── README.md
```

---

## Build Instructions

- **VS Code + EIDE**: Open `USER/LED.code-workspace` with the EIDE extension (ARM Compiler 5 / AC5) and click **Build** → **Flash (ST-Link)**.
- **Keil MDK-ARM**: Open `USER/LED.uvprojx`, install `Keil.STM32F1xx_DFP` if required, and build target `LED`.

> **Note**: Third-party proprietary board-vendor helper files originally bundled in the template were replaced with clean MIT-licensed implementations (`SYSTEM/delay/`, `SYSTEM/sys/`, and `HARDWARE/LED/`).

---

## License & Attributions

The **MIT License** (see [LICENSE](LICENSE)) applies only to the author's original application code and clean-room implementations: the closed-loop/open-loop PI speed controller and 16-bit encoder wrap-around accumulation (`USER/stm32f10x_it.c`), interactive UART CLI (`USER/main.c`), interrupt-driven ring-buffer `USART2` driver (`SYSTEM/usart/usart2.*`), `PWM_SetPercent()` extension, and clean-room `SYSTEM/delay/`, `SYSTEM/sys/`, and `HARDWARE/LED/` drivers.

The base peripheral initialization boilerplate in `HARDWARE/ENCODER/`, `HARDWARE/Motor/`, and `HARDWARE/tmr/` is adapted from an undergraduate Motion Control course starter template (retained with original attribution; not re-licensed under MIT). See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for STMicroelectronics STM32F10x Standard Peripheral Library, ARM CMSIS, and course starter template attributions.