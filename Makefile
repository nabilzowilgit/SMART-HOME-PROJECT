MCU    = atmega32
F_CPU  = 16000000UL
TARGET = SmartHome

SRC = $(wildcard APP/*.c APP/*/*.c HAL/*/*.c MCAL/*/*.c MCAL/*/*/*.c)
OBJ = $(addprefix build/,$(SRC:.c=.o))

CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -std=gnu99 -Wall -funsigned-char -ffunction-sections -fdata-sections
LDFLAGS = -mmcu=$(MCU) -Wl,--gc-sections

all: build/$(TARGET).hex size

build/%.o: %.c
	@mkdir -p $(dir $@)
	avr-gcc $(CFLAGS) -c $< -o $@

build/$(TARGET).elf: $(OBJ)
	avr-gcc $(LDFLAGS) $(OBJ) -o $@

build/$(TARGET).hex: build/$(TARGET).elf
	avr-objcopy -O ihex -R .eeprom $< $@

size: build/$(TARGET).elf
	avr-size -C --mcu=$(MCU) $<

clean:
	rm -rf build

.PHONY: all size clean
