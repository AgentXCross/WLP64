<img src="WLP64.png" alt="WLP64" width="450">

<br> </br>

<img src="compiler/compiler_banner.png" alt="WLP64" width="900">

**Still in development**

This repo contains implementations for a WLP4 compiler, ARM64 assembler (on a subset of instructions), linker, loader, and a CPU emulator, all written in C++17 using a primarily procedural approach. 

## Table of Contents
- [Disclaimer](#disclaimer)
- [What is WLP4](#what-is-wlp4)
- [Repo Structure](#root-repo-structure)
- [WLP4 Compiler](#wlp4-compiler)
- [ARM64 Assembler](#arm64-assembler)
- [Linker and ARMCOM Files](#linker-and-armcom-object-files)
- [Loader](#loader)
- [CPU Emulator](#cpu-emulator)
- [ARM64 Runtime Procedures](#arm64-runtime-procedures)

## Disclaimer

WLP64 is a personal project developed independently beyond the scope of the University of Waterloo's CS 241 course. 

This project builds on concepts introduced in CS 241, but it has been substantially extended and modified. None of the code in this entire repository is copied from any code written by myself in CS 241 assignments. 

The compiler implementations are distributed as precompiled static libraries rather than source code. 
The source code for the remaining components, including the assembler, linker, loader, and CPU emulator, are publicly available, as they differ substantially from the coursework.

## What is WLP4?

WLP4 (Waterloo Language Plus Pointers Plus Procedures) is a small, statically typed, procedural programming language. It is a small subset of C/C++ and is pronounced will-p-four. 

WLP4 supports integer arithmetic, pointers/arrays and pointer arithmetic, dynamic memory allocation, conditional statements, `while` loops, functions/procedures, and recursion. WLP4 consists of 2 types: `long` and `long*`. A `long` is a 8 byte signed integer, and a `long*` is an 8 byte pointer to an object of type `long` or `NULL`. 

Instead of the main function being the entry point of a program, a WLP4 program must contain the `wain` function as the main entry point. The `wain` function must have exactly 2 parameters. The type of the first parameter can either be `long` or `long*`. The type of the second parameter must be a `long`. When the first parameter is a `long*`, the input to the program on the command-line is a list of integers. The second parameter implicitly becomes the length of the input array. When the first parameter is a `long`, the program takes exactly 2 arguments on the command-line.

All procedures in WLP4 must return a long. In all procedures, declarations must always come first. `long` variables can only be initialized to non-negative integers. `long*` variables can only be initialized to `NULL`. 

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
├── optimizer.h/cpp     # Code Generation Optimizations
└── lib/                # Compiler Distribution
    ├── macos-arm64/
    │   └── libwlp64compiler.a
    ├── macos-x86_64/
    │   └── libwlp64compiler.a
    └── linux-x86_64/
        └── libwlp64compiler.a
```

### Building and Running the Compiler

These commands build only the compiler. Use these commands if you want to produce the intermediates of the compiler. 

The compiler implementation is distributed as a precompiled static library (libwlp64compiler.a). Its source code is not publicly distributed. Only the headers are publicly available.

Libaries are provided for the following platforms:

| Platform | Architecture |
|---|---|
| macOS | ARM64 (Apple Silicon) |
| macOS | x86-64 (Intel) |
| Intel | x86-64 (Intel/AMD) |

The Makefile automatically selects the appropriate library for the user's operating system and architecture. A compatible C++17 compiler is required. From the top level,

```bash
make compiler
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

Scanning converts WLP4 source code into a sequence of tokens. A token has a kind (syntactic category) and a lexeme (the actual sequence of chars from the source code). The scanner uses a DFA (Deterministic Finite Automaton) and the SMM (Simplified Maximal Munch) algorithm. 

A DFA is a 5-tuple:

$$M = (Q, \Sigma, \delta, q_0, A)$$

$Q$ is the set of all states, $\Sigma$ is the alphabet (set of all possible characters), $\delta(s, c)$ is a partial transition function mapping a state and input character to a new state, $q_0$ is the initial state, and $A$ is the set of all accepting states. The DFA definition for WLP4 is provided [here](compiler/wlp4dfa.h). It is written entirely by me. 

The SMM algorithm begins in the initial state. We read in characters one at a time and using the partial transition function, we determine the next state. The mapping is a partial transition function because not all combinations of $\delta(s, c), s \in Q, c \in \Sigma$ are defined. We enter an error state when the mapping isn't defined, we encounter a character not in the alphabet, or we encounter a whitespace. Once in an error state, if we are in an accepting state, we reset the current state back to the initial state, and emit the lexeme we just built up. We can then determine the kind of the token by a combination of the accepting state and the lexeme. If we aren't in an accepting state during an error, the algorithm errors out and the input program was not valid.

Below is a pseudocode representation of the SMM algorithm

```
input is a sequence of characters of the input
curr_state = q0
k = input.length()

i = 0
lexeme = ""

while (i <= k):
    if (i == k) next_state = error
    else next_state = delta(curr_state, input[i])

    if (next_state = error):
        if (curr_state in accepting_states):
            emit(lexeme);
            lexeme = ""
            curr_state = q0
        else:
            ERROR OUT
        
        if (i == k) END ALGORITHM

    else:
        curr_state = next_state
        lexeme += input[i]
        i = i + 1;
```

The output produced by scanning is a sequence of tokens, which is fed into the next phase of the compiler.

### Parsing/Syntactic Analysis

Parsing converts a sequence of tokens into a parse tree representation of the program. The parser uses WLP4's Context-Free Grammar (CFG) and a SLR(1) bottom-up parsing to determine whether the token sequence forms a syntactically valid WLP4 program. Syntactically valid means that the order of the tokens is valid. For instance, 

A Context-Free Grammar defines the syntactic structure of a language using a collection of production rules. It is is a 4-tuple:

$$G = (N, T, P, S)$$

* $N$ is the set of all non-terminals. Non-terminals represent grammatical structures.
* $T$ is the set of all terminals. Terminals correspond to token kinds produced by the scanner.
* $P$ is the set of all production rules. Production rules have the form $A \rightarrow \alpha, A \in N, \alpha \in (N \cup T)*$. 
* $S$ is the start symbol. The start symbol represents the complete program. The goal of SLR(1) parsing is to use the production rules in reverse to collapse the program into the start symbol.

WLP4's CFG is not publicly provided.

### Semantic Analysis

### Code Generation

### Optimizations

## ARM64 Assembler 

### Preprocessing

### Scanning/Tokenization

### Building the Symbol Table

### Resolve

### Encoding Instructions and ARMCOM Output

## Linker and ARMCOM (Object) Files 

### ARMCOM File Format

## Loader

## CPU Emulator

## ARM64 Runtime Procedures

### init

### new

### delete

### print
