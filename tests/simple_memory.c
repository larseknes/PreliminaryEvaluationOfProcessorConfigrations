#include <stdint.h>
#include <stdio.h>

#ifndef ITERATIONS
#define ITERATIONS 100
#endif

#define SIZE 1024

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

volatile uint64_t memory[SIZE];

int main(void)
{
    // start of measurement reading
    uint64_t start_cycles;
    uint64_t end_cycles;
    
    uint64_t start_instructions;
    uint64_t end_instructions;
    
    start_instructions = read_instructions();
    start_cycles = read_cycles();
    
    uint64_t real_iterations = ITERATIONS;
    if(ITERATIONS > 1000){
        real_iterations = ITERATIONS / 100;
    }
    
    // end of measurement reading
    for(uint64_t j = 0; j < real_iterations; j++){
        uint64_t checksum = 0;
    
        // Write to memory
        for (uint64_t i = 0; i < SIZE; i++) {
            memory[i] = i;
        }
    
        // Read from memory
        for (uint64_t i = 0; i < SIZE; i++) {
            checksum += memory[i];
        }
    
        if (checksum != 523776) {
            return 1;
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