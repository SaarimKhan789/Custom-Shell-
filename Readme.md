# Custom Shell Documentation

## Overview

This shell program provides a basic command-line interface for executing commands. It demonstrates fundamental concepts such as process creation, command parsing, and input/output redirection. The shell supports built-in commands like <b>cd</b>, <b>exit</b>, and <b>help</b>, as well as external commands.

## Implementation Details

### Data Structures

- **Shell**: A structure to store the current working directory.

### Functions

#### intializeShell(Shell \*shell)

Initializes the shell by clearing the current directory string.

#### updateCurrentDirectory(Shell \*shell)

Updates and prints the current working directory.

#### parseInput(char \*input, char \*\*args)

Parses the input string into an array of arguments.

#### executeCommand(char \*\*args)

Forks a child process to execute an external command using `execvp`.

#### builtInCommands(char \*\*args)

Handles built-in commands like `cd`, `exit`, and `help`. If the command is not built-in, it calls `executeCommand`.

#### IORedirection(char \*\*args)

Handles input and output redirection. It forks a child process to execute the command with the specified redirections.

#### processCommand(char \*input)

Processes the input command. It checks for redirection operators and calls the appropriate functions to handle the command.

### Main Function

The main function initializes the shell, continuously prompts the user for input, and processes the input commands.

## Usage

1. **Starting the Shell**: Compile and run the shell program.

   ```sh
   gcc -o shell shell.c
   ./shell
   ```

2. **Built-in Commands**:

   - `cd <directory>`: Change the current directory.
   - `exit`: Exit the shell.
   - `help`: Display help information.

3. **External Commands**: You can run any external command available in your system's PATH.

   ```sh
   ls
   ```

4. **Input/Output Redirection**:
   - Redirect input from a file:
     ```sh
     command < inputfile
     ```
   - Redirect output to a file:
     ```sh
     command > outputfile
     ```

## Process Tree Visualization

Below is a screenshot visualizing the process tree where you can see that your custom shell has created child processes:

## In Mac System(Unix):

![Process Tree](/img.png)

## In Linux System ( Ubuntu):

![Process Tree](/img1.png)
![Process Tree](/img2.png)
![Process Tree](/img3.png)

This visualization helps in understanding how the shell forks child processes to execute commands.
