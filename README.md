# C++ Custom Shell

A lightweight, custom command-line shell written in C++. This project provides a functional Unix-like shell environment with features such as running external programs, changing directories, piping commands, and a customized color prompt inspired by Kali Linux.

## Features

- **Custom Prompt**: Displays the current username, hostname, and working directory with terminal colors (e.g., `┌──(user@host) - [dir] └─$ `).
- **Built-in Commands**: 
  - `cd`: Change the current working directory, with support for the `~` shortcut to navigate to the home directory.
  - `pwd`: Print the current working directory.
  - `exit`: Terminate the shell.
- **External Commands**: Executes standard Unix utilities (e.g., `ls`, `echo`, `cat`) using `fork` and `execvp`.
- **Piping Support**: Allows chaining multiple commands together using the `|` operator (e.g., `ls -l | grep "txt" | wc -l`).
- **Basic String Parsing**: Handles basic space-separated arguments and ignores trailing or surrounding quotes during parsing.

## Prerequisites

- A Unix-like operating system (Linux or macOS).
- A C++ compiler (e.g., `g++` or `clang++`).

## Installation

1. Clone the repository or download the source code:
   ```bash
   cd cpp-shell
   ```

2. Compile the shell usin.g your preferred C++ compiler:
   ```bash
   g++ -o myshell "shell code.cpp"
   ```

## Usage

1. Run the compiled executable:
   ```bash
   ./myshell
   ```

2. The shell will start in your home directory. You can type commands just as you would in a regular terminal:
   ```bash
   ┌──(user@linux) - [/home/user]
   └─$ ls -l | grep "Desktop"
   ```

3. To exit the shell, type:
   ```bash
   exit
   ```

## Code Structure

- **Parsing**: The shell reads input from `std::cin` and tokenizes it into arguments, splitting by spaces and pipe (`|`) symbols.
- **Execution**: The `logic()` function processes single commands using `fork()` and `execvp()`, or handles pipelines by setting up file descriptors and piping standard output to standard input for chained commands.
- **System Calls**: Makes heavy use of standard POSIX system calls (`unistd.h`, `sys/wait.h`) for process management.

## Limitations

- No support for logical operators (`&&`, `||`).
- Redirection (`>`, `<`, `>>`) is not currently implemented.
- Arrow keys for history navigation and tab completion are not supported out of the box.
