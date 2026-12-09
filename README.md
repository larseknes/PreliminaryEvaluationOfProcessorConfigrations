# Quick guide for setting up environment and running benchmarks
This quick guide describeds how to build and simulate the different processor configurations developed in this project. At least 32 GiB of available memory is recommended, as the CVA6 configuration likes to consume memory during compilation

The project was developed and evaluated using the following software versions:
- Anaconda3/2025.06-1
- GCC/15.2.0
- Verilator 5.008 (CVA6)
- Verilator 5.022 (BOOM and VexiiRiscv)

The guide is divided into two workflows, one for CVA6 and one for BOOM and VexiiRiscv, due to differences in Verilator version requirements.

## Chipyard setup
From the root directory execute:
- ./build-setup.sh riscv-tool
- source env.sh

## initialize the submodules
ensure that the following modules are initialized
- git submodule update --init --recursive ./generators/vexiiriscv
- git submodule update --init --recursive ./generators/cva6
- git submodule update --init --recursive ./generators/boom


## CVA6 configurations
### Installation of Verilator-5.008
CVA6 requires a patched version of Verilator-5.008 which is provided in the CVA6 root directory
1. initialize the following variables
    export NUM_JOBS=8
    export VERILATOR_INSTALL_DIR=<installation-path>/verilator-5.008

2. execute the following command to start installing verilator 5.008
    source generators/cva6/src/main/resources/cva6/vsrc/cva6/verif/regress/install-verilator.sh

3. Ensure that verilator installed succesfully, and that correct verilator verison is used
    unset VERILATOR_ROOT
    export PATH="$VERILATOR_INSTALL_DIR/bin:$PATH"
    verilator --version

the available configurations are called:
- smallerCVA6Config
- defaultCVA6Config
- biggerCVA6Config

### compiling and running benchmarks, NB! the CVA6 configurations require 1 verilator thread in order to compile and simulate
1. ensure that you are in the sims folder, with the correct verilator version and activated the conda environment
2. run the build command for a CVA6 configurations
```bash
    make -j 16 run-binary-fast \
    CONFIG=<configuration>Config \
    BINARY=chipyard/tests/build/hello.riscv \
    LOADMEM=1 \
    VERILATOR_THREADS=1
```
## VexiiRiscv and BOOM configurations
The available configurations are:
- SingleLaneVexiiRiscvConfig
- DualLaneVexiiRiscvConfig
- SmallBoomV3Config
- MediumBoomV3Config

## VexiiRiscv and BOOM configurations
1. ensure that you are in the sims folder, with the correct verilator version and activated the conda environment
2. run the build command with BOOM and VexiiRiscv configurations
```bash
    make -j 16 run-binary-fast \\
    CONFIG=<configuration>Config \\ 
    BINARY=chipyard/tests/build/hello.riscv \\
    LOADMEM=1 \\
    VERILATOR_THREADS=8
```
If you have already changed the Verilator version you can either start a new terminal and set the source to env.sh again or you can do the following:
- unset VERILATOR_ROOT
- source env.sh


## Project developed benchmarks
The project developed benchmarks are the following:
Arithmetic
- simple_addition
- simple_multiplication
- simple_division
Control-flow
- if
Memory
- simple_memory
Program
- simple_program
