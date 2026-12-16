#include <stdio.h>

// data section: Global variable initialized with a specific value
int data_global_variable = 0x12345678;

// .rodata section: String literal stored in the read-only data segment
const char *text_string_literal = "Text Segment Verification";

// text section: Function code stored in the text segment
void check_execution() {
    printf("Executing within the text segment instruction block.\n");
}

int main() {
    printf("Addresses:\n");
    printf("Data (Global Initialization): %p\n", (void*)&data_global_variable);
    printf("Text (String Literal): %p\n", (void*)text_string_literal);
    printf("Text Code (Function): %p\n", (void*)&check_execution);
    check_execution();

    // Breakpoint here
    printf("Ready for Text/Data segment inspection!\n");
    return 0;
}