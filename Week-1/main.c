#include <stdint.h>

#define RCC_APB2ENR   (*(volatile uint32_t*) 0x40021018)
#define GPIOC_CRH     (*(volatile uint32_t*) 0x40011004)
#define GPIOC_ODR     (*(volatile uint32_t*) 0x4001100C)
#define GPIOA_CRL     (*(volatile uint32_t*) 0x40010800)
#define GPIOA_ODR     (*(volatile uint32_t*) 0x4001080C)
#define GPIOA_IDR     (*(volatile uint32_t*) 0x40010808)
#define STK_CTRL  (*(volatile uint32_t*) 0xE000E010)
#define STK_LOAD  (*(volatile uint32_t*) 0xE000E014)
#define STK_VAL   (*(volatile uint32_t*) 0xE000E018)

void delay_ms(uint32_t ms) {
    STK_LOAD = 8000 * ms - 1; // 8 MHz clock -> 8000 cycles per ms
    STK_VAL = 0;              // Clear counter
    STK_CTRL = 5;             // Enable SysTick, use processor clock (CLKSOURCE=1, ENABLE=1)
    
    // Wait for COUNTFLAG (bit 16) to set
    while (!(STK_CTRL & (1 << 16)));
    
    STK_CTRL = 0;             // Stop timer
}

int main(void) {
    // 1. Enable GPIOC clock (bit 4)
    RCC_APB2ENR |= (1 << 2) | (1 << 4);

    GPIOA_CRL &= ~(0xF << 0); // Clear bits 3:0
    GPIOA_CRL |=  (0x8 << 0); // CNF=10 (binary 1000 = 8), MODE=00
    GPIOA_ODR |= (1 << 0);
    
    // 2. Configure PC13 as output push-pull (Mode=10, CNF=00 for bits 23:20 in CRH)
    GPIOC_CRH &= ~(0xF << 20); // Clear bits
    GPIOC_CRH |=  (0x2 << 20); // Set mode to 2 MHz output
    
    
    while (1) {
    // Check button on PA0 (0 = pressed because of pull-up)
    if (!(GPIOA_IDR & (1 << 0))) {
        // Toggle PC13 (XOR bit 13) and wait 500 ms
        GPIOC_ODR ^= (1 << 13);
        delay_ms(500);
    } else {
        // Turn LED off when button is released (PC13 is active-low: 1 = OFF)
        GPIOC_ODR |= (1 << 13);
    }
}
}