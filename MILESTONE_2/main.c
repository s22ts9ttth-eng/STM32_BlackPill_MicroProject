#include "stm32f4xx.h"

int main(void)
{
RCC->AHB1ENR |= (1U << 2);

GPIOC->MODER &= ~(3U << 26);
GPIOC->MODER |= (1U << 26);

GPIOC->BSRR = (1U << 29);

while (1)
{
}
}