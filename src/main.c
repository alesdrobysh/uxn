#include <stdio.h>
#include "execute.h"

static int execute_rom(Uxn* vm, const char* filename);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file.rom>\n", argv[0]);
        return 1;
    }

    Uxn *vm = uxn_create();

    if (vm == NULL) {
        fprintf(stderr, "Failed to create a VM\n");
        return 1;
    }

    int result = execute_rom(vm, argv[1]);

    uxn_destroy(vm);

    return result;
}

int execute_rom(Uxn* vm, const char* filename) {
    UxnLoadResult load_result = uxn_load_rom(vm, filename);

    if (load_result == UXN_LOAD_EMPTY) {
        fprintf(stderr, "ROM file is empty\n");
    }

    if (load_result == UXN_LOAD_TOO_LARGE) {
        fprintf(stderr, "ROM file is too large\n");
    }

    if (load_result == UXN_LOAD_OPEN_ERROR) {
        fprintf(stderr, "Can't open the ROM file\n");
    }

    if (load_result == UXN_LOAD_READ_ERROR) {
        fprintf(stderr, "Can't read the ROM file\n");
    }

    if (load_result != UXN_LOAD_OK) {
        return (int)load_result;
    }

    UxnRunResult run_result = uxn_run(vm, 1000000);

    if (run_result == UXN_RUN_STEP_LIMIT) {
        fprintf(stderr, "Step limit achieved\n");
    }

    if (run_result == UXN_RUN_UNSUPPORTED) {
        fprintf(stderr, "Unsupported opcode at 0x%04X\n", (unsigned)uxn_get_pc(vm));
    }

    return (int)run_result;
}
