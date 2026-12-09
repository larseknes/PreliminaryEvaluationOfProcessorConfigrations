#include <stdio.h>
#include <stdint.h>

#ifndef ITERATIONS
#define ITERATIONS 10000
#endif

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

int main(void)
{
    
    // start of measurement reading
    uint64_t start_cycles;
    uint64_t end_cycles;
    
    uint64_t start_instructions;
    uint64_t end_instructions;
    
    start_instructions = read_instructions();
    start_cycles = read_cycles();
    // end of measurement reading
    
    int i;
    int j;
    int divisor = 2;
    asm volatile("": "+r"(divisor));
    
    for(int k = 0; k < ITERATIONS; k++){
        j = 1024;
        for(int i = 0; i < 10; i++) {
            j = j / divisor;

            asm volatile("" : "+r"(j));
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
    
    //failed test
    if (j != 1) {
        printf("RESULT: FAIL | ");
        printf("j: %d | ", j);
        return j;
    }
    
    //print metrics to log-file
    printf("RESULT: PASS | ");
    printf("CYCLES: %u | ", (unsigned int)cycles);
    printf("INSTRUCTIONS: %u | ", (unsigned int)instructions);
    printf("CPI_X1000: %u | ", (unsigned int)cpi_x1000);
    printf("IPC_X1000: %u | ", (unsigned int)ipc_x1000);
    
    //finished ok
    return 0;
}