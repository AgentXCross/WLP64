# WLP64: WLP4 Compiler, ARM64 Assembler, Linker, Loader, and CPU Emulator

This repo contains implementations for a WLP4 (Subset of C/C++) compiler, ARM64 assembler (on a subset of instructions), linker, loader, and a CPU emulator, all written in C++17 using a primarily procedural approach.

## Root Repo Structure
```
WLP64/
├── compiler/           # WLP4 -> ARM64 assembly
├── assembler/          # ARM64 assembly -> ARMCOM (object) file
├── linker/             # ARMCOM files -> linked executable
├── loader/             # Executable -> emulator memory
├── emulator/           # ARM64 machine code execution
├── common/             # ARMCOM format, utilities
├── tests/              # Unit and integration tests
├── examples/           # Example WLP4 and ARM64 programs
├── wlp64_main.cpp      # Main program
└── README.md
```
(Still in development).

## 1. WLP4 Compiler 
```
WLP64/compiler/
├── structs.h           # Compiler structures
├── rules.h             # CFG production rules
├── cfg.h               # WLP4 context-free grammar
└── 
```
The job of the compiler is to convert WLP4 code into ARM64 assembly. The process consists

## 2. ARM64 Assembler 

## 3. Linker and ARMCOM Files 

## 4. Loader

## 5. CPU Emulator
