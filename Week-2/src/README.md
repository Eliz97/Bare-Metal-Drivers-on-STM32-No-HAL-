# Week 2 — Bare-Metal STM32F103C8 UART, Ring Buffer & Echo

## Overview
Bare-metal UART driver for the **STM32F103C8** (Blue Pill) using **USART2** (`PA2` TX, `PA3` RX) at **9600 baud** (`8 MHz` PCLK1), featuring:
- Direct register initialization (`RCC`, `GPIOA`, `USART2`, `NVIC`)
- `printf` / `_write()` retargeting over `USART2`
- Interrupt-driven receive (`USART2_IRQHandler`) into a **64-byte circular ring buffer** (`ringbuf_push` / `ringbuf_pop`)
- Non-blocking main-loop echo of received bytes

## Folder Structure
```text
week2/
├── src/
│   ├── uart.h
│   ├── uart.c
│   └── ringbuf.c
├── terminal.png
└── README.md
