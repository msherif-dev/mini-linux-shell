# Mini Linux Shell

A simple Linux shell written in C.

## Implemented Features


- [x] Command loop
- [x] Command parsing
- [x] fork() / execvp()
- [x] Built-in commands (cd, pwd, exit)
- [x] I/O Redirection (<, >, >>)
- [x] Pipes (|)
- [x] Background Jobs (&)
- [x] Signal Handling (SIGINT, SIGCHLD)

## Planned Features

- [ ] Command history
- [ ] Arrow key navigation
- [ ] Environment variable expansion ($HOME, $PATH)
- [ ] Wildcard expansion (*.c)
- [ ] Job control (jobs, fg, bg)
- [ ] Auto-completion (Tab)
- [ ] Configuration file (.myshellrc)
- [ ] Command aliases


## Build

```bash
gcc main.c -o myshell

## System Calls Used

fork()

execvp()

waitpid()

dup2()

pipe()

open()

close()

chdir()

getcwd()

signal()

