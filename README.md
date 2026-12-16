# Bare-Metal STM32F103 Drivers (No HAL)

## Overview
Writing bare-metal drivers from scratch for the STM32F103 (Blue Pill) using the ARM Cortex-M reference manual. No ST HAL or Arduino libraries are used.

## Hardware & Tools
- **Board:** STM32F103C8T6 "Blue Pill" (or Wokwi simulator)
- **Toolchain:** arm-none-eabi-gcc / PlatformIO
- **Peripherals:** On-board LED, Pushbutton, MPU6050 (I2C), USB-UART adapter.

## Pin Mapping
- **LED:** PC13 (Active-low)
- **Button:** PA0 (Input with pull-up)
- **UART TX/RX:** PA9 / PA10
- **I2C SCL/SDA:** PB6 / PB7

---
## Week 1: Blink from Registers & Button Input

- **RCC Configuration:** Enabled the peripheral clocks for GPIOC and GPIOA via the Reset and Clock Control register (`RCC_APB2ENR`).
- **GPIO Output (LED):** Configured pin PC13 as a General Purpose Output Push-Pull to control the on-board LED.
- **GPIO Input (Button):** Configured pin PA0 as an input with an internal pull-up resistor using the configuration (`CNF`) and output data (`ODR`) registers.
- **SysTick Delay:** Implemented a precise software delay function using the ARM Cortex-M SysTick timer.
- **Register Documentation:** Documented memory offsets and bitfields for all used registers (`RCC`, `GPIOx_CRL`, `GPIOx_ODR`, and `GPIOx_IDR`).
  
- ### Week 1 Register Documentation

- **RCC_APB2ENR** (Offset: 0x18)
  - Bit 2 (IOPAEN): Enables clock for GPIO Port A (Set to 1)
  - Bit 4 (IOPCEN): Enables clock for GPIO Port C (Set to 1)

- **GPIOC_CRH** (Offset: 0x04)
  - Bits [23:20] (MODE13, CNF13): Configures PC13 (On-board LED) as Output Push-Pull, max speed 2MHz.

- **GPIOA_CRL** (Offset: 0x00)
  - Bits [3:0] (MODE0, CNF0): Configures PA0 (Button) as Input with Pull-up.

- **SysTick Control and Status Register (STK_CTRL)**
  - Bit 0 (ENABLE): Starts the SysTick timer.
  - Bit 2 (CLKSOURCE): Selects processor clock.
    
- **STK_LOAD** (Address: 0xE000E014)
  - SysTick Reload Value Register (sets the countdown period).

- **STK_VAL** (Address: 0xE000E018)
  - SysTick Current Value Register (reads the current countdown value / resets counter on write).
 
- **GPIOA_CRL / GPIOA_ODR** (Offset `0x00` / `0x0C`):
  - `ODR0` (bit 0): Set to `1` to enable the internal pull-up resistor on PA0 when configured as an input.
    
- **GPIOA_IDR** (Offset `0x08`):
  - `IDR0` (bit 0): Read-only bit capturing the state of PA0 (`0` when button pressed, `1` when pulled high).
    
- **GPIOC_ODR** (Offset `0x0C`):
  - `ODR13` (bit 13): Controls the output state of PC13 (`0` turns the LED ON, `1` turns it OFF).
