#include <stdio.h>

int main() {
    int mem[1024];          // data memory (word addressed)
    int *p = &mem[16];      // address 64 = word index 16 (64 / 4)

    int i = 0;              // x6
    int value = 12;         // x7

    while (i < 10) {        // x10 = 10
        *p = value;         // sw x7, 0(x5)
        p = p + 1;          // addi x5, x5, 4  (+4 bytes = next int)
        value = value + 12; // addi x7, x7, 12
        i = i + 1;          // addi x6, x6, 1
    }

    while (1);              // jal x0, 0  (stop here forever)
}