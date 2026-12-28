#include "uart.h"
#include <stdio.h>
#include <sys/stat.h>
#include <errno.h>

#define RCC_APB2ENR   (*(volatile uint32_t *)0x40021018UL)
#define RCC_APB1ENR   (*(volatile uint32_t *)0x4002101CUL)
#define GPIOA_CRL     (*(volatile uint32_t *)0x40010800UL)

#define USART2_BASE   0x40004400UL
#define USART2_SR     (*(volatile uint32_t *)(USART2_BASE + 0x00UL))
#define USART2_DR     (*(volatile uint32_t *)(USART2_BASE + 0x04UL))
#define USART2_BRR    (*(volatile uint32_t *)(USART2_BASE + 0x08UL))
#define USART2_CR1    (*(volatile uint32_t *)(USART2_BASE + 0x0CUL))

#define NVIC_ISER1    (*(volatile uint32_t *)0xE000E104UL)

/* 8 MHz PCLK1: 8,000,000 / (16 * 9600) = 52.0833 -> mantissa 52 (0x34), fraction 1 (0x1) => 0x0341 */
#define PCLK1_HZ      8000000UL
#define BAUD_RATE     9600UL

void my_uart_init(void) {
    ringbuf_init();

    /* Enable GPIOA clock (APB2 bit 2) and USART2 clock (APB1 bit 17) */
    RCC_APB2ENR |= (1UL << 2);
    RCC_APB1ENR |= (1UL << 17);

    /* PA2 (bits 11:8): AF push-pull 50 MHz (0xB); PA3 (bits 15:12): Floating input (0x4) */
    GPIOA_CRL &= ~(0xFFUL << 8);
    GPIOA_CRL |=  (0xBUL << 8) | (0x4UL << 12);

    /* Configure USART2 BRR for 9600 baud at 8 MHz PCLK1 */
    uint32_t brr = ((PCLK1_HZ * 16UL) + (BAUD_RATE / 2UL)) / BAUD_RATE;
    uint32_t mantissa = brr / 16UL;
    uint32_t fraction = brr % 16UL;
    USART2_BRR = (mantissa << 4) | (fraction & 0x0FUL);

    /* Enable USART2 (UE=13), RXNE interrupt (RXNEIE=5), Transmitter (TE=3), Receiver (RE=2) */
    USART2_CR1 |= (1UL << 13) | (1UL << 5) | (1UL << 3) | (1UL << 2);

    /* Enable USART2 global interrupt (IRQ 38 -> ISER1 bit 6) and global interrupts */
    NVIC_ISER1 |= (1UL << (38U - 32U));
    __asm volatile ("cpsie i" : : : "memory");
}

void uart_write(char c) {
    while (!(USART2_SR & (1UL << 7))) { /* Wait until TXE (bit 7) is set */
    }
    USART2_DR = (uint8_t)c;
}

void uart_write_str(const char *s) {
    if (s == NULL) {
        return;
    }
    while (*s != '\0') {
        if (*s == '\n') {
            uart_write('\r');
        }
        uart_write(*s++);
    }
}

int _write(int file, char *ptr, int len) {
    (void)file;
    for (int i = 0; i < len; i++) {
        if (ptr[i] == '\n') {
            uart_write('\r');
        }
        uart_write(ptr[i]);
    }
    return len;
}

extern char _ebss;

void *_sbrk(ptrdiff_t incr) {
    static char *heap_end = NULL;
    char *prev_heap_end;

    if (heap_end == NULL) {
        heap_end = &_ebss;
    }
    prev_heap_end = heap_end;
    heap_end += incr;
    return (void *)prev_heap_end;
}

int _close(int file) { (void)file; return -1; }
int _fstat(int file, struct stat *st) { (void)file; st->st_mode = S_IFCHR; return 0; }
int _isatty(int file) { (void)file; return 1; }
int _lseek(int file, int ptr, int dir) { (void)file; (void)ptr; (void)dir; return 0; }
int _read(int file, char *ptr, int len) { (void)file; (void)ptr; (void)len; return 0; }
int _kill(int pid, int sig) { (void)pid; (void)sig; errno = EINVAL; return -1; }
int _getpid(void) { return 1; }
void _exit(int status) { (void)status; while (1) {} }

void USART2_IRQHandler(void) {
    /* Check RXNE (bit 5) and read USART2_DR to clear the flag */
    if (USART2_SR & (1UL << 5)) {
        char ch = (char)(USART2_DR & 0xFFU);
        (void)ringbuf_push(ch);
    }
}
