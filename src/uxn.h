#ifndef UXN_H
#define UXN_H

#include <stdint.h>
#include <stdbool.h>
#include "stack.h"

#define UXN_ROM_START 0x0100
#define UXN_RAM_SIZE 65536
#define UXN_ROM_MAX (UXN_RAM_SIZE - UXN_ROM_START)
#define UXN_DEV_SIZE 256

typedef enum {
    UXN_LOAD_OK = 0,
    UXN_LOAD_OPEN_ERROR,
    UXN_LOAD_READ_ERROR,
    UXN_LOAD_EMPTY,
    UXN_LOAD_TOO_LARGE
} UxnLoadResult;

typedef struct {
    uint8_t ram[UXN_RAM_SIZE];
    uint16_t pc;
    UxnStack working;
    UxnStack ret;
    uint8_t dev[UXN_DEV_SIZE];
} Uxn;

Uxn *uxn_create(void);
void uxn_destroy(Uxn *vm);
void uxn_init(Uxn *vm);
UxnLoadResult uxn_load_rom(Uxn *vm, const char *filename);

void uxn_set_pc(Uxn *vm, uint16_t address);
uint16_t uxn_get_pc(const Uxn *vm);

#endif
