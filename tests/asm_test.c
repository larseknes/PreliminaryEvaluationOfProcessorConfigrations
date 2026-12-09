#include <stdint.h>

int main(void)
{
    uint64_t value;

    asm volatile ("csrr %0, cycle"
                  : "=r"(value) :: "memory");

    return 0;
}