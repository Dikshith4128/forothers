/* STM32G0B1RE Linker Script */
ENTRY(Reset_Handler)

_estack = ORIGIN(RAM) + LENGTH(RAM);


_Min_Heap_Size  = 0x200;
_Min_Stack_Size = 0x400;
/* Memory regions (check STM32G0B1RE datasheet) */
MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 144K
}

/* Stack at top of RAM */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
  /* Vector Table (interrupts) */
  .isr_vector :
  {
    KEEP(*(.isr_vector))   /* startup vector table */
  } >FLASH

  /* Program code + read-only data */
  .text :
  {
    *(.text*)              /* code */
    *(.rodata*)            /* read-only data */
    KEEP(*(.init))
    KEEP(*(.fini))
  } >FLASH

  /* Initialized data section (copied from FLASH to RAM) */
  .data : AT (LOADADDR(.text) + SIZEOF(.text))
  {
    _sdata = .;            /* start of .data in RAM */
    *(.data*)              /* initialized variables */
    _edata = .;            /* end of .data in RAM */
  } >RAM

  /* This tells startup code where to copy from in FLASH */
  _sidata = LOADADDR(.data);

  /* Uninitialized data (zero-initialized at runtime) */
  .bss :
  {
    _sbss = .;             /* start of .bss */
    *(.bss*)               /* uninitialized variables */
    *(COMMON)
    _ebss = .;             /* end of .bss */
  } >RAM

  /* Heap + Stack area */
  ._user_heap_stack :
  {
    . = ALIGN(8);
    PROVIDE(end = .);
    PROVIDE(_end = .);
  } >RAM
}

