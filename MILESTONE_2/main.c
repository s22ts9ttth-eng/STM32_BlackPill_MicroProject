#include "stm32f4xx.h"

void USART2_init(void) {
// 1. Clock gating: GPIOA (AHB1) and USART2 (APB1)
RCC->AHB1ENR |= (1U << 0);
RCC->APB1ENR |= (1U << 17);

// 2. PA2 (TX) and PA3 (RX) to Alternate Function mode (10)
GPIOA->MODER &= ~((3U << 4) | (3U << 6));
GPIOA->MODER |= ((2U << 4) | (2U << 6));

// 3. Route PA2 and PA3 to AF7 (USART2) in AFR[0] (AFRL)
GPIOA->AFR[0] &= ~((0xFU << 8) | (0xFU << 12));
GPIOA->AFR[0] |= ((7U << 8) | (7U << 12));

// 4. Baud rate: 9600 @ 16 MHz -> BRR = 0x0683
USART2->BRR = (104U << 4) | 3U;

// 5. Enable Transmitter, Receiver, and Peripheral
USART2->CR1 = (1U << 3) | (1U << 2); // TE, RE
USART2->CR1 |= (1U << 13);            // UE enable
}

void uart_write(uint8_t c) {
while (!(USART2->SR & (1U << 7))) { } // Poll TXE
USART2->DR = (uint8_t)c;
}

void uart_print(const char *str) {
while (*str) {
uart_write(*str++);
}
}

int main(void) {
USART2_init();

// On-board KEY button on PA0 (GPIOA clock already on from USART2_init)
GPIOA->MODER &= ~(3U << (0 * 2)); // Input mode (00)
GPIOA->PUPDR &= ~(3U << (0 * 2));
GPIOA->PUPDR |= (1U << (0 * 2)); // Pull-up (01)

uart_print("\r\n[SYSTEM] Milestone 2 USART2 Telemetry Ready.\r\n");

uint32_t prev_state = 1;
while (1) {
    uint32_t current_state = (GPIOA->IDR & (1U << 0)) ? 1 : 0;

    // Detect falling edge (active-low button pressed)
    if (prev_state == 1 && current_state == 0) {
        uart_print("EVENT: Button Pressed!\r\n");
        for (volatile int i = 0; i < 100000; i++); // Crude debounce
    }
    prev_state = current_state;
}
}