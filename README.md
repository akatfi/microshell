# Microshell

A minimal shell written in C that executes commands, supports pipelines, and handles command sequencing.

## Overview

Microshell is a small Unix-like shell implementation. It runs external commands, chains them with pipes (`|`) or semicolons (`;`), and includes a built-in `cd` command.

## Features

### Supported behavior
- **External command execution**: Runs any executable through `execve`.
- **Built-in `cd`**: Changes the current working directory.
- **Pipes (`|`)**: Redirects stdout of one command to stdin of the next.
- **Semicolons (`;`)**: Executes commands sequentially.

### Process management
- Uses `fork()` to spawn child processes.
- Uses `pipe()` for inter-process communication.
- Uses `waitpid()` to synchronize command execution.

## Build

```bash
gcc -Wall -Wextra -Werror microshell.c -o microshell
```

## Usage

```bash
./microshell [command1] [args...] [separator] [command2] [args...] ...
```

## Examples

Simple command:
```bash
./microshell /bin/ls -l
```

Sequential commands with semicolon:
```bash
./microshell /bin/ls -l ";" /bin/echo "Done"
```

Pipe usage:
```bash
./microshell /bin/ls "|" /usr/bin/grep microshell
```

Pipes and semicolons together:
```bash
./microshell /bin/ls "|" /usr/bin/grep .c ";" /bin/echo "C files found"
```

Built-in `cd`:
```bash
./microshell cd /tmp ";" /bin/pwd
```

## Code structure

### Data structure
- **`t_shell`**: Linked-list node that represents one command.
  - `cmds`: Command and arguments as a NULL-terminated string array.
  - `wait`: Execution mode (`1` = wait for completion, `0` = pipe to next command).
  - `next`: Pointer to the next command.

### Main functions
- **`return_shell()`**: Parses arguments and builds the linked list of commands.
- **`execut_cmd()`**: Executes commands with pipe and wait handling.
- **`ft_cd()`**: Implements the built-in `cd` command.
- **`ft_put_error()`**: Writes error messages to stderr.

## Error handling

The program handles these common errors:
- **`error: cd: bad arguments`**: Invalid argument count for `cd`.
- **`error: cd: cannot change directory to [path]`**: Failed directory change.
- **`error: cannot execute [command]`**: Command execution failed.

## Limitations

- No redirection support (`>`, `<`, `>>`).
- No environment variable expansion.
- No quote-aware argument parsing for grouped strings.
- No glob expansion (`*`, `?`).
- No command history.
- Commands generally need explicit paths (for example `/bin/ls` instead of `ls`).

## Technical notes

- Pipes and separators must be provided as separate arguments.
- `cd` is the only built-in command.
- Child processes are used for executable commands.
- The shell waits for all running commands before exiting.

## Author

Educational project focused on Unix shell behavior and process management.
