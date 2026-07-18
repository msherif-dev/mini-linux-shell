# Mini Linux Shell

A simple Linux shell written in C.

## Implemented Features

- Command loop
- Command parsing
- Process creation using fork()
- Program execution using execvp()
- Parent-child synchronization using waitpid()
- Built-in commands:
  - cd
  - exit
  - pwd
- I/O Redirection

## Future Features

- Pipes
- Background Jobs
- Signal Handling

## Build

```bash
gcc main.c -o myshell

