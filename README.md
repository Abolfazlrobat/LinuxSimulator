
# Linux Simulator

A command-line Linux simulator written in C++17 for the Advanced Programming course.

The project uses an **in-memory virtual file system**. Files and directories exist only while the program is running. No real files or directories on the computer are accessed or modified.

## Features

### Required Commands

| Command | Usage | Description |
|---|---|---|
| `pwd` | `pwd` | Prints the absolute path of the current directory. |
| `cd` | `cd [DIRECTORY]` | Changes the current directory. Without an argument, goes to `/home/ali`. |
| `ls` | `ls [-l] [-a] [PATH...]` | Lists directory contents or displays file information. |
| `file` | `file PATH...` | Detects the type of files and directories. |
| `mv` | `mv [-i] [-f] [-n] [-v] SOURCE... DESTINATION` | Moves or renames files and directories. |
| `nano` | `nano FILE` | Creates or edits a virtual text file. |
| `exit` | `exit` | Exits the simulator. |

The shell also supports:

- Absolute and relative paths.
- Home directory shortcut (`~`).
- Current and parent directory shortcuts (`.` and `..`).
- Wildcard expansion: `*`, `?`, `[abc]`, and `[!abc]`.
- Command options and error handling.

### Additional Features

Two additional features are implemented:

**1. tree [DIRECTORY]**

Displays the directory hierarchy using tree branch characters.

Example:

```bash
tree Documents
```

If no directory is provided, the current directory is displayed.

**2. history**

Displays a numbered list of commands entered during the current execution.

Example:

```bash
history
```

Both features have automated tests.

## Initial Virtual File System

The simulator creates its virtual directory tree at startup and sets the current directory to:

```text
/home/ali
```

The initial file system contains directories such as:

- `/bin`
- `/etc`
- `/home`
- `/root`
- `/tmp`
- `/usr`
- `/var`

It also includes sample files and directories required by the assignment.

All changes made using `nano` and `mv` affect only the virtual file system.

The virtual file system is reset when the program starts again.

## Build and Run

The project uses C++17.

To compile the application using GCC, run this command from the project root:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -I. Context.cpp Directory.cpp File.cpp FileSystem.cpp Node.cpp Shell.cpp commands/BigDashTreeCommand.cpp commands/CdCommand.cpp commands/ExitCommand.cpp commands/FileCommand.cpp commands/HistoryCommand.cpp commands/LsCommand.cpp commands/MvCommand.cpp commands/NanoCommand.cpp commands/PwdCommand.cpp main.cpp -o LinuxSimulator
```

Run the program:

```bash
./LinuxSimulator
```

## Automated Tests

To compile the test program:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -I. Context.cpp Directory.cpp File.cpp FileSystem.cpp Node.cpp Shell.cpp commands/BigDashTreeCommand.cpp commands/CdCommand.cpp commands/ExitCommand.cpp commands/FileCommand.cpp commands/HistoryCommand.cpp commands/LsCommand.cpp commands/MvCommand.cpp commands/NanoCommand.cpp commands/PwdCommand.cpp tests/Test.cpp -o tests_run
```

Run the tests:

```bash
./tests_run
```

The test suite contains 31 automated tests covering:

- Basic shell commands.
- File and directory operations.
- Wildcard expansion.
- Error handling.
- The `tree` and `history` features.
- Important `mv` edge cases.

In the latest verification environment:

```text
Passed: 31
Failed: 0
Total: 31
```

## Design and Architecture

The project follows object-oriented programming principles.

- `Node` is the base class for file system nodes.
- `File` and `Directory` inherit from `Node`.
- `Directory` manages its child nodes.
- `FileSystem` manages the virtual file system and path resolution.
- Each command is implemented in a separate class derived from `Command`.
- `Shell` stores commands in a `std::map` and executes them by name.
- `Context` provides access to the file system and input/output streams.
- `ShellError` is used for exception-based error handling.

### Class Diagram

```mermaid
classDiagram
    Node <|-- File
    Node <|-- Directory

    Command <|-- PwdCommand
    Command <|-- CdCommand
    Command <|-- LsCommand
    Command <|-- FileCommand
    Command <|-- MvCommand
    Command <|-- NanoCommand
    Command <|-- ExitCommand
    Command <|-- BigDashTreeCommand
    Command <|-- HistoryCommand

    FileSystem --> Directory
    Directory o-- Node
    Shell --> FileSystem
    Shell --> Context
    Shell --> Command
    Context --> FileSystem
```

## Project Work

This is an individual project.

The implementation, integration, and automated tests were completed individually by one student.

Therefore, a two-person A/B task division does not apply.

## Project Scope

This repository implements the first phase of the assignment.

Features assigned to later phases, such as `mkdir`, `rm`, `cp`, `rmdir`, redirection, pipes, links, permissions, and executing real programs, are not included in this phase.


## Running in Visual Studio

1. Open the project folder in Visual Studio.
2. Make sure all source files are included in the project.
3. Set the language standard to C++17.
4. Build the project.
5. Run the application.

The project can also be compiled using GCC with the commands provided above.