#include "uart.h"

static volatile char rx_buf[RX_BUF_SIZE];
static volatile uint8_t head = 0U;
static volatile uint8_t tail = 0U;

void ringbuf_init(void) {
    head = 0U;
    tail = 0U;
}

int ringbuf_push(char c) {
    uint8_t next_head = (uint8_t)((head + 1U) % RX_BUF_SIZE);
    if (next_head == tail) {
        return -1; /* Buffer full; drop incoming byte */
    }
    rx_buf[head] = c;
    head = next_head;
    return 0;
}

int ringbuf_pop(char *c) {
    if (c == NULL || head == tail) {
        return -1; /* Buffer empty */
    }
    *c = rx_buf[tail];
    tail = (uint8_t)((tail + 1U) % RX_BUF_SIZE);
    return 0;
}

uint8_t ringbuf_is_empty(void) {
    return (uint8_t)(head == tail);
}
