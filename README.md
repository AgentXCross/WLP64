# WLP64: WLP4 Compiler, ARM64 Assembler, and CPU Emulator

This repo contains implementations for a WLP4 (Subset of C/C++) compiler, ARM64 assembler (on a subset of instructions), linker, loader, and a CPU emulator, all written in C++17 using a primarily procedural approach.

## Repo Structure
```
WLP64/
├── compiler/           # WLP4 -> ARM64 assembly
├── assembler/          # ARM64 assembly -> ARMCOM (object) file
├── linker/             # ARMCOM files -> linked executable
├── loader/             # Executable -> emulator memory
├── emulator/           # ARM64 machine code execution
├── common/             # Shared types, object-file format, utilities
├── tests/              # Unit and integration tests
├── examples/           # Example WLP4 and ARM64 programs
├── wlp64_main.cpp      # Main program
└── README.md
```
(Still in development).