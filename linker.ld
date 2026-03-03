/* RK3506 Cortex-M0 MCU SRAM window used by AMP / rk3506-mcu: 0xFFF84000 */
MEMORY
{
  mcu_ram (rwx) : ORIGIN = 0xFFF84000, LENGTH = 64K
}

/* Symbols for startup code */
_estack = ORIGIN(mcu_ram) + LENGTH(mcu_ram);

SECTIONS
{
  .isr_vector :
  {
    KEEP(*(.isr_vector))
  } > mcu_ram

  .text :
  {
    *(.text*)
    *(.rodata*)
  } > mcu_ram

  .data : AT(ADDR(.text) + SIZEOF(.text))
  {
    _sidata = LOADADDR(.data);
    _sdata  = .;
    *(.data*)
    _edata  = .;
  } > mcu_ram

  .bss (NOLOAD) :
  {
    _sbss = .;
    *(.bss*)
    *(COMMON)
    _ebss = .;
  } > mcu_ram

  /DISCARD/ :
  {
    *(.comment*)
    *(.note*)
  }
}
