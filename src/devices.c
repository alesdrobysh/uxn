#include <stdio.h>

#include "devices.h"

static uint8_t read8(const uint8_t *memory, uint8_t address) {
    return memory[address];
}

static void write8(uint8_t *memory, uint8_t address, uint8_t value) {
    memory[address] = value;
}

static uint16_t read16(const uint8_t *memory, uint8_t address) {
    uint8_t big = memory[address];

    uint8_t little_address = address + 1;
    uint8_t little = memory[little_address];

    uint16_t result = (uint16_t)((big << 8) + little);

    return result;
}

static void write16(uint8_t *memory, uint8_t address, uint16_t value) {
    uint8_t little_address = address + 1;

    memory[address] = (uint8_t)(value >> 8);
    memory[little_address] = (uint8_t)value;
}

uint16_t device_read(Uxn *vm, uint8_t port, bool short_mode) {
    if (short_mode) {
        return read16(vm->dev, port);
    } else {
        return read8(vm->dev, port);
    }
}

void device_write(Uxn *vm, uint8_t port, uint16_t value, bool short_mode) {
    
    
    if (short_mode) {
        write16(vm->dev, port, value);
    } else {
        write8(vm->dev, port, (uint8_t)value);
    }
    
    switch (port) {
        case 0x18:
            fputc(value, stdout);
            break;
        case 0x19:
            fputc(value, stderr);
            break;
    }
}
