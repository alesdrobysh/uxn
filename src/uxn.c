#include "uxn.h"
#include "memory.h"
#include <stdlib.h>
#include <stdio.h>

void uxn_init(Uxn *vm) {
    fill_bytes(vm->ram, UXN_RAM_SIZE, 0);
    fill_bytes(vm->dev, UXN_DEV_SIZE, 0);
    fill_bytes(vm->working.data, UXN_STACK_SIZE, 0);
    fill_bytes(vm->ret.data, UXN_STACK_SIZE, 0);
    vm->working.pointer = 0;
    vm->ret.pointer = 0;
    vm->pc = 0x0100;
}

void uxn_set_pc(Uxn *vm, uint16_t address) {
    vm->pc = address;
}

uint16_t uxn_get_pc(const Uxn *vm) {
    return vm->pc;
}

Uxn *uxn_create(void) {
    Uxn *vm = malloc(sizeof *vm);

    if (vm == NULL) {
        return NULL;
    }

    uxn_init(vm);
    
    return vm;
}

UxnLoadResult uxn_load_rom(Uxn *vm, const char* filename) {
    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        return UXN_LOAD_OPEN_ERROR;
    }

    size_t bytes_read = fread(&vm->ram[UXN_ROM_START], 1, UXN_ROM_MAX, file);
    uint8_t extra = 0;
    bool has_extra = fread(&extra, 1, 1, file) == 1;

    UxnLoadResult result = UXN_LOAD_OK;

    if (bytes_read == 0) {
        result = UXN_LOAD_EMPTY;
    }

    if (bytes_read == UXN_ROM_MAX && has_extra) {
        result =  UXN_LOAD_TOO_LARGE;
    }

    if (ferror(file)) {
        result =  UXN_LOAD_READ_ERROR;
    }

    if (fclose(file) != 0) {
        result = UXN_LOAD_READ_ERROR;
    }

    return result;
}

void uxn_destroy(Uxn *vm) {
    free(vm);
}
