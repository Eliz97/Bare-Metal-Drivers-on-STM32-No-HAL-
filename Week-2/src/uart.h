#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <stddef.h>

#define RX_BUF_SIZE 64U

/* Ring buffer API (implemented in src/ringbuf.c) */
void ringbuf_init(void);
int ringbuf_push(char c);
int ringbuf_pop(char *c);
uint8_t ringbuf_is_empty(void);

/* USART2 API (implemented in src/uart.c) */
void my_uart_init(void);
void uart_write(char c);
void uart_write_str(const char *s);

#endif /* UART_H */
