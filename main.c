#include <stdint.h>

#define GPIO1_BASE        0xFF870000u

#define GPIO_SWPORT_DR    0x00u  /* data register */
#define GPIO_SWPORT_DDR   0x04u  /* direction register */

#define GPIO1_PIN_B1_BIT  9u
#define GPIO1_PIN_B1_MASK (1u << GPIO1_PIN_B1_BIT)

static inline void delay(volatile uint32_t d)
{
  while (d--) {
    __asm__ volatile ("nop");
  }
}

int main(void)
{
  volatile uint32_t * const gpio1_dr  = (uint32_t *)(GPIO1_BASE + GPIO_SWPORT_DR);
  volatile uint32_t * const gpio1_ddr = (uint32_t *)(GPIO1_BASE + GPIO_SWPORT_DDR);

  /* Set GPIO1_B1 as output */
  *gpio1_ddr |= GPIO1_PIN_B1_MASK;

  /* Simple blink loop: toggling around ~1–2 Hz depending on M0 clock */
  for (;;)
  {
    *gpio1_dr ^= GPIO1_PIN_B1_MASK;
    delay(2000000u);
  }
}
