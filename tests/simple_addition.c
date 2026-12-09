#include <stdio.h>
#include <stdint.h>

//#ifndef ITERATIONS
#define ITERATIONS 10000
//#endif

static inline uint64_t read_cycles(void)
{
    uint64_t value;
    asm volatile ("csrr %0, cycle"
                  : "=r"(value) :: "memory");
    return value;
}

static inline uint64_t read_instructions(void)
{
    uint64_t value;
    asm volatile ("csrr %0, instret"
                  : "=r"(value) :: "memory");
    return value;
}

int main(void) {
    // start of measurement reading
    uint64_t start_cycles;
    uint64_t end_cycles;
    
    uint64_t start_instructions;
    uint64_t end_instructions;
    
    start_instructions = read_instructions();
    start_cycles = read_cycles();
    // end of measurement reading

    int64_t a = 1;
    int64_t b = 2;
    int64_t c = 4;

    for (int i = 0; i < ITERATIONS; i++) {
        a = a + 1;
        b = b + a;
        c = c + b;

        a = a + 7;
        b = b + 13;
        c = c + 31;

        if (c > 1000000) {
            a = 1;
            b = 2;
            c = 4;

            asm volatile("" : "+r"(a), "+r"(b), "+r"(c));
        }
    }

    //reading end of test data
    end_cycles = read_cycles();
    end_instructions = read_instructions();

    uint64_t cycles = end_cycles - start_cycles;

    uint64_t instructions = end_instructions - start_instructions;

    uint64_t cpi_x1000 = 0;
    uint64_t ipc_x1000 = 0;

    if (instructions != 0) {
        cpi_x1000 = (cycles * 1000) / instructions;
    }

    if (cycles != 0) {
        ipc_x1000 = (instructions * 1000) / cycles;
    }
    
    //print metrics to log-file
    printf("RESULT: PASS | ");
    printf("CYCLES: %u | ", (unsigned int)cycles);
    printf("INSTRUCTIONS: %u | ", (unsigned int)instructions);
    printf("CPI_X1000: %u | ", (unsigned int)cpi_x1000);
    printf("IPC_X1000: %u | ", (unsigned int)ipc_x1000);

    return 0;
}