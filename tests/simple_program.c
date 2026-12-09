#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#define size 64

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

unsigned int state = 123456789;

static inline unsigned int xorshift32(void)
{
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return state;
}

void multiply(double *buffer, double *matA, double *matB, int i, int j){
    for(int idx = 0; idx < size; idx++){
        buffer[i * size + j] += matA[i * size + idx] * matB[idx * size + j];
    }
}

void add(double *buffer, double *matA, double *matB, int i, int j){
    buffer[i * size + j] = matA[i * size + j] + matB[i * size + j];
}


void fill_mat(bool version, double *mat){
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            if(version){
                mat[i * size + j] = ((double)(i % 3) / 3.14) + (double)(j % 17) / 2.77;
            }
            else{
                mat[i * size + j] = ((double)(i % 13) * 3.14) + (double)(j % 7) * 2.77;
            }
        }
    }
}

int main(){
    // start of measurement reading
    uint64_t start_cycles;
    uint64_t end_cycles;
    
    uint64_t start_instructions;
    uint64_t end_instructions;
    
    start_instructions = read_instructions();
    start_cycles = read_cycles();
    // end of measurement reading

    double *matA = malloc(size * size * sizeof(double));
    double *matB = malloc(size * size * sizeof(double));
    double *buffer = malloc(size * size * sizeof(double));

    fill_mat(true, matA);
    fill_mat(false, matB);

    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            if(xorshift32() & 1){
                multiply(buffer, matA, matB, i, j);
            }
            else{
                add(buffer, matA, matB, i, j);
            }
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