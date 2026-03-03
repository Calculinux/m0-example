#include <stdint.h>

/* These are defined by the linker script */
extern uint32_t _sidata;  /* start of init values for .data in flash */
extern uint32_t _sdata;   /* start of .data in RAM */
extern uint32_t _edata;   /* end of .data in RAM */
extern uint32_t _sbss;    /* start of .bss in RAM */
extern uint32_t _ebss;    /* end of .bss in RAM */
extern uint32_t _estack;  /* top of stack */

int main(void);

/* Default handler */
void Default_Handler(void)
{
  while (1) { }
}

/* Weak aliases for unused IRQs (you can extend if needed) */
void NMI_Handler            (void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler      (void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler            (void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler         (void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler        (void) __attribute__((weak, alias("Default_Handler")));

/* Reset handler: basic C runtime init then jump to main */
void Reset_Handler(void)
{
  uint32_t *src, *dst;

  /* Copy .data from load address to RAM */
  src = &_sidata;
  dst = &_sdata;
  while (dst < &_edata) {
    *dst++ = *src++;
  }

  /* Zero-fill .bss */
  dst = &_sbss;
  while (dst < &_ebss) {
    *dst++ = 0;
  }

  /* Call main (should never return) */
  main();

  /* If main returns, just loop */
  while (1) { }
}

/* Minimal vector table at start of image */
__attribute__((section(".isr_vector")))
void (* const g_pfnVectors[])(void) =
{
  (void (*)(void))(&_estack), /* Initial stack pointer */
  Reset_Handler,              /* Reset */
  NMI_Handler,                /* NMI */
  HardFault_Handler,          /* HardFault */
  0,                          /* Reserved */
  0,                          /* Reserved */
  0,                          /* Reserved */
  0,                          /* Reserved */
  0,                          /* Reserved */
  0,                          /* Reserved */
  0,                          /* Reserved */
  SVC_Handler,                /* SVC */
  0,                          /* Reserved */
  0,                          /* Reserved */
  PendSV_Handler,             /* PendSV */
  SysTick_Handler             /* SysTick */
  /* Further IRQ vectors could follow here if needed */
};
