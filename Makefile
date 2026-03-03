CROSS_COMPILE ?= arm-none-eabi-
CC      := $(CROSS_COMPILE)gcc
OBJCOPY := $(CROSS_COMPILE)objcopy

CFLAGS  := -mcpu=cortex-m0 -mthumb -O2 -ffreestanding -fno-builtin \
           -Wall -Wextra -Werror \
           -ffunction-sections -fdata-sections

LDFLAGS := -Tlinker.ld -nostartfiles -nostdlib -Wl,--gc-sections

SRCS    := startup.c main.c
OBJS    := $(SRCS:.c=.o)

all: m0-gpio1_b1-blink.elf m0-gpio1_b1-blink.bin

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

m0-gpio1_b1-blink.elf: $(OBJS) linker.ld
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $@

m0-gpio1_b1-blink.bin: m0-gpio1_b1-blink.elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -f $(OBJS) m0-gpio1_b1-blink.elf m0-gpio1_b1-blink.bin

.PHONY: all clean
