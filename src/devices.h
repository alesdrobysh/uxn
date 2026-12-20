#ifndef UXN_DEVICES_H
#define UXN_DEVICES_H

#include <stdbool.h>
#include "uxn.h"

uint16_t device_read(Uxn *vm, uint8_t port, bool short_mode);
void device_write(Uxn *vm, uint8_t port, uint16_t value, bool short_mode);

#endif