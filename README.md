# Minishell

*This project has been created as part of the 42 curriculum by dufama, marguima.*

## Description

Minishell is a simplified implementation of a Unix shell, inspired by Bash. The goal of this project is to deepen understanding of system programming concepts, including process creation, signal handling, file descriptors, and command parsing. This project recreates core shell functionalities such as command execution, pipes, redirections, environment variable management, and built-in commands.

The project implements a complete shell pipeline: tokenization of user input, parsing with syntax validation, variable expansion (including `$?` for exit status), Abstract Syntax Tree (AST) construction for command representation, and execution with proper process management. Special attention has been given to memory management, signal handling (SIGINT, SIGQUIT), and edge case handling to ensure robustness.

### Key Features

- **Command Execution**: Execute system commands using PATH resolution
- **Built-in Commands**: Implementation of `echo`, `cd`, `pwd`, `export`, `unset`, `env`, and `exit`
- **Pipes**: Support for multiple pipes (`|`) to chain commands
- **Redirections**: Input (`<`), output (`>`), append (`>>`), and here-documents (`<<`)
- **Variable Expansion**: Environment variable expansion (`$VAR`) and exit status (`$?`)
- **Quote Handling**: Proper handling of single quotes (`'`) and double quotes (`"`)
- **Signal Management**: Handling of `Ctrl-C` (SIGINT), `Ctrl-D` (EOF), and `Ctrl-\` (SIGQUIT)
- **History**: Command history management using readline

## Instructions

### Prerequisites

The project requires the following to be installed on your system:
- `gcc` or `cc` compiler
- `make` build system
- `readline` library (including development headers)

On macOS (using Homebrew):
```bash
brew install readline
```

On Ubuntu/Debian:
```bash
sudo apt-get install libreadline-dev
```

### Compilation

To compile the project, simply run:
```bash
make
```

This will generate an executable named `minishell` in the root directory.

### Cleaning

To remove object files:
```bash
make clean
```

To remove object files and the executable:
```bash
make fclean
```

To recompile from scratch:
```bash
make re
```

### Execution

Run the shell by executing:
```bash
./minishell
```

You will be greeted with a custom welcome screen and the prompt `Minishell : ` where you can enter commands.

### Usage Examples

Here are some examples of what you can do with Minishell:

**Basic commands:**
```bash
Minishell : ls -la
Minishell : pwd
Minishell : echo Hello World
```

**Pipes:**
```bash
Minishell : ls | grep minishell | wc -l
Minishell : cat file.txt | grep "pattern" | sort
```

**Redirections:**
```bash
Minishell : echo "test" > output.txt
Minishell : cat < input.txt
Minishell : ls >> output.txt
```

**Here-documents:**
```bash
Minishell : cat << EOF
> line 1
> line 2
> EOF
```

**Variable expansion:**
```bash
Minishell : echo $USER
Minishell : export MY_VAR=42
Minishell : echo $MY_VAR
Minishell : ls /invalid/path ; echo $?
```

**Quote handling:**
```bash
Minishell : echo "Hello $USER"
Minishell : echo 'Hello $USER'
Minishell : echo "test with spaces" | cat
```

**Built-in commands:**
```bash
Minishell : cd /tmp
Minishell : pwd
Minishell : export PATH=/usr/bin:/bin
Minishell : unset MY_VAR
Minishell : env
Minishell : exit 42
```

## Project Architecture

The project is organized into distinct modules, each responsible for a specific phase of shell execution:

### Directory Structure

```
minishell/
├── include/
│   └── minishell.h           # Main header file
├── libft/                     # Custom C library (libft, printf, GNL)
├── src/
│   ├── tokenisation/          # Lexical analysis (input → tokens)
│   ├── parsing/               # Syntax validation
│   ├── expension/             # Variable expansion ($VAR, $?)
│   ├── ast/                   # Abstract Syntax Tree construction
│   ├── ast_exec/              # AST execution (commands, pipes, redirections)
│   ├── built_in/              # Built-in command implementations
│   └── env/                   # Environment variable management
├── main.c                     # Entry point and REPL loop
└── Makefile                   # Build configuration
```

### Execution Pipeline

1. **Input Reading**: Using `readline()` for user input with history support
2. **Tokenization**: Breaking input into tokens (words, operators, quotes)
3. **Token Merging**: Handling quotes and creating logical tokens
4. **Variable Expansion**: Expanding `$VAR` and `$?` in appropriate contexts
5. **Syntax Checking**: Validating token sequences for correct shell grammar
6. **AST Construction**: Building a tree structure representing command hierarchy
7. **Execution**: Traversing the AST and executing commands with proper process management
8. **Cleanup**: Freeing all allocated memory and resetting state

### Technical Choices

- **AST Representation**: Commands and operators are represented as a binary tree structure, making it easier to handle complex pipelines and nested redirections
- **Garbage Collector**: Custom garbage collector implemented to track and free dynamically allocated memory, especially for heredoc temporary files
- **Signal Handling**: Global signal variable (`g_signal`) to track interruptions and adjust exit status accordingly
- **Token Merging**: Special handling for quotes and variable assignments to create coherent tokens before parsing
- **Heredoc Implementation**: Heredocs are processed before command execution and stored in temporary files

### Memory Management

The project includes:
- Systematic freeing of all data structures (tokens, AST nodes, environment list)
- Garbage collector for tracking heredoc temporary files
- Proper cleanup on exit and error conditions
- No memory leaks when tested with valgrind (on valid inputs)

## Resources

### Official Documentation

- [Bash Manual](https://www.gnu.org/software/bash/manual/bash.html) - Official GNU Bash reference manual
- [POSIX Shell Command Language](https://pubs.opengroup.org/onlinepubs/9699919799/utilities/V3_chap02.html) - POSIX standard for shell behavior
- [Advanced Programming in the UNIX Environment (APUE)](https://stevens.netmeister.org/631/) - Classic reference for Unix system programming
- [readline Documentation](https://tiswww.cwru.edu/php/chet/readline/rltop.html) - GNU Readline library documentation

### Tutorials and Articles

- [Writing Your Own Shell](https://www.cs.purdue.edu/homes/grr/SystemsProgrammingBook/Book/Chapter5-WritingYourOwnShell.pdf) - Tutorial on shell implementation
- [Building a Shell - Part 1](https://indradhanush.github.io/blog/writing-a-unix-shell-part-1/) - Blog series on shell development
- [The TTY demystified](https://www.linusakesson.net/programming/tty/) - Understanding terminal behavior
- [Pipes and Forks Explained](https://www.rozmichelle.com/pipes-forks-dups/) - Process management and file descriptors

### AI Usage

AI tools (ChatGPT, Claude) were used during the development of this project for the following purposes:

1. **Concept Clarification**:
   - Understanding AST construction for shell commands
   - Clarifying Unix process management (fork, execve, wait)
   - Understanding file descriptor manipulation for redirections

2. **Code Review**:
   - Reviewing code structure and suggesting improvements
   - Identifying potential edge cases
   - Memory management validation

3. **Documentation**:
   - Translating this README from french to english
   - Clarifying technical concepts for comments
   - Create resources of learning

**Note**: All core logic, algorithms, and implementation were designed and written by the project authors. AI was used as a learning aid, not as a code generation tool for the main functionality.

## Authors

- **dufama** - Dusan Fama
- **marguima** - Marcello Guimaraes

*42 Lausanne - January 2025*
