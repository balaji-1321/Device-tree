# Makefile to build the bare-metal app and device trees.
# Requires: arm-none-eabi-gcc, arm-none-eabi-ld, arm-none-eabi-objcopy, dtc
# Adjust CROSS prefix if needed.

CROSS = arm-none-eabi-
CC = $(CROSS)gcc
OBJCOPY = $(CROSS)objcopy
CFLAGS = -mcpu=cortex-m4 -mthumb -Os -ffreestanding -nostdlib -Wall -Wextra -g
LDSCRIPT = linker.ld
SRCS = app.c libfdt.c
OBJS = $(SRCS:.c=.o)

DTC = dtc
DTC_FLAGS = -I dts -O dtb

all: led_app.bin stm32f407.dtb leds-overlay.dtbo

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

led_app.elf: $(OBJS) $(LDSCRIPT)
	$(CC) $(CFLAGS) -T $(LDSCRIPT) -o $@ $(OBJS)

led_app.bin: led_app.elf
	$(OBJCOPY) -O binary $< $@

stm32f407.dtb: stm32f407.dts
	$(DTC) -I dts -O dtb -o $@ $<

leds-overlay.dtbo: leds-overlay.dts
	$(DTC) -I dts -O dtb -o leds-overlay.dtbo leds-overlay.dts

clean:
	rm -f *.o *.elf *.bin *.dtb *.dtbo

.PHONY: all clean
