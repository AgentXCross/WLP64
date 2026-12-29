<img src="WLP64.png" alt="WLP64" width="450">

**Still in development**

This repo contains implementations for a WLP4 compiler, ARM64 assembler (on a subset of instructions), linker, loader, and a CPU emulator, all written in C++17 using a primarily procedural approach. 

## What is WLP4?

WLP4 (Waterloo Language Plus Pointers Plus Procedures) is a small, statically typed, procedural programming language. It is a small subset of C/C++ and is pronounced will-p-four. 

WLP4 supports integer arithmetic, pointers/arrays and pointer arithmetic, dynamic memory allocation, conditional statements, `while` loops, functions/procedures, and recursion. WLP4 consists of 2 types: `long` and `long*`. A `long` is a 8 byte signed integer, and a `long*` is an 8 byte pointer to an object of type `long` or `NULL`. 

Instead of the main function being the entry point of a program, a WLP4 program must contain the `wain` function as the main entry point. The `wain` function must have exactly 2 parameters. The type of the first parameter can either be `long` or `long*`. The type of the second parameter must be a `long`. When the first parameter is a `long*`, the input to the program on the command-line is a list of integers. The second parameter implicitly becomes the length of the input array. When the first parameter is a `long`, the program takes exactly 2 arguments on the command-line.

All procedures in WLP4 must return a long. In all procedures, declarations must always come first. long variables can only be initialized to positive integers or 0. long* variables can only be initialized to NULL. 

All `if`-statements must have a corresponding `else`-statement, even if its empty. `else-if` statements do not exist. Array indexing with `[]` is not allowed, instead pointer arithmetic must be used. There is no unary `-` operator, negative numbers must be assigned using `0 - x`. Global variables are not allowed. Conditions can only use comparisions such as `==`, `!=`, `<`, ... All procedures can only have one `return` statement.

`println()` prints an integer in decimal followed by a newline. `putchar()` prints a single byte as a character. `getchar()` reads one character from standard input and returns its value as a long.

Below is an example program showing the restrictive syntax of WLP4. The program takes subtracts one from every element in the input array, makes an identical copy of the array on the heap, and then deletes the array:
``` cpp
long sub1map(long *arr, long len) {
    long negativeone = 0;
    long idx = 0;

    negativeone = 0 - 1;

    while (idx < len) {
        *(arr + idx) = *(arr + idx) + negativeone;
        idx = idx + 1;
    }

    return negativeone;
}

long wain(long *arr, long len) {
    long idx = 0;
    long anotheridx = 0;
    long sink = 0;

    long *arrcopy = NULL;

    sink = sub1map(arr, len);

    arrcopy = new long[len];
    while (idx < len) {
        *(arrcopy + idx) = *(arr + idx);
        idx = idx + 1;
    }

    while (anotheridx < len) {
        println(*(arrcopy + anotheridx));
        anotheridx = anotheridx + 1;
    }

    delete[] arrcopy;

    return 0;
}
```

## Root Repo Structure
```
WLP64/
├── compiler/           # WLP4 (.wlp4) -> ARM64 assembly (.arm64)
├── assembler/          # ARM64 assembly (.arm64) -> ARMCOM/object file (.armcom)
├── linker/             # ARMCOM files (.armcom) -> linked executable (.exe)
├── loader/             # Linked Executable (.exe)  -> emulator memory
├── emulator/           # ARM64 machine code interpretation and execution
├── shared/             # ARMCOM format
├── tests/              # Unit and integration tests
├── examples/           # Example WLP4 and ARM64 programs
├── main.cpp            # Main Entry Point 
└── README.md
```

## WLP4 Compiler 

The job of the compiler is to convert WLP4 code into ARM64 assembly. The process consists of 4 parts. Scanning/Lexical Analysis converts WLP4 code into a sequence of tokens (A token is a 2-tuple (kind, lexeme)) using **Simplified Maximal Munch (SMM)**. Parsing/Syntactic Analysis takes the sequence of tokens and WLP4's **context-free grammar (CFG)** to ensure the order of tokens is synatactically valid. We use **SLR(1)** parsing (Simple Left-to-Right Rightmost Derivation in reverse with 1 token lookahead) to generate the programs parse tree. Semantic Analysis augments the parse tree to include types, and checks for semantic errors. Code Generation uses the augmented parse tree to generate ARM64 assembly. 

```
WLP64/compiler/
├── compiler.h/cpp      # Compiler Entry Point
├── main.cpp            # Compiler Entry Point for running it independently
├── structs.h           # Compiler structures
├── rules.h             # CFG production rules
├── cfg.h               # WLP4 context-free grammar
├── wlp4dfa.h           # WLP4 DFA definition
├── utils.h             # Shared utilities
├── scanner.h/cpp       # Scanning/Lexical Analysis
├── parser.h/cpp        # Parsing/Syntactic Analysis
├── semantic.h/cpp      # Semantic Analysis
├── codegen.h/cpp       # Code Generation
└── optimizer.h/cpp     # Code Generation Optimizations
```

### Building and Running the Compiler

These commands build only the compiler. Use these commands if you want to produce the intermediates of the compiler. 

From the top level,

```bash
make compiler       # Creates the wlp4-compiler executable
./wlp4-compiler [flag] <input.wlp4>
```

* `[flag]`: Optional compiler flag (at most one)
* `<input.wlp4>`: WLP4 source file

**Compiler Flags:**

| Flag | Description |
|---|---|
| `-s` | Generate a `.wlp4scan` file containing scanned tokens. |
| `-p` | Generate a `.wlp4parse` file containing the parse tree. |
| `-t` | Generate a `.wlp4type` file containing the typed/augmented parse tree. |
| No flag or `-c` | Compile the source into ARM64 assembly `.arm64` file. |

### Scanning/Lexical Analysis

### Parsing/Syntactic Analysis

### Semantic Analysis

### Code Generation

### Optimizations

## ARM64 Assembler 

### Scanning/Tokenization

### Pass 1: Building the Symbol Table

### Pass 2: Resolve and Validate

### Pass 3: Encoding Instructions

## Linker and ARMCOM (Object) Files 

### ARMCOM File Format

## Loader

## CPU Emulator
