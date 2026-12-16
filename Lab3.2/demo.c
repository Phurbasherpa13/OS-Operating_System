#include <stdio.h>
#include <stdlib.h>

int bss_global_var;

int main() {
    int stack_local_var = 42;

    int *heap_var = (int*)malloc(sizeof(int));
    if (heap_var == NULL) {
        return 1;
    }
    *heap_var = 99;

    printf("Addresses\n");
    printf("BSS (Global): %p\n", (void*)&bss_global_var);
    printf("Stack (Local): %p\n", (void*)&stack_local_var);
    printf("Heap (Dynamic): %p\n", (void*)heap_var);

    printf("Ready for GDB inspection!\n");
    return 0;
}