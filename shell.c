#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define INPUT_SIZE 1024
#define TOKENS_SIZE 100

typedef struct {
    char currentDir[INPUT_SIZE];
}Shell;

void intializeShell(Shell *shell);
void updateCurrentDirectory(Shell *shell);
void parseInput(char *input, char **args);
void executeCommand(char **args);
void builtInCommands(char **args);
void IORedirection(char **args);
void processCommand(char *input);


void intializeShell(Shell *shell){
    memset(shell->currentDir,'\0',sizeof(shell->currentDir));
}

void updateCurrentDirectory(Shell *shell){
    
    if(getcwd(shell->currentDir,sizeof(shell->currentDir))!=NULL){
        printf("%s$: ",shell->currentDir);
    }
    else{
        perror("getcwd"); //  current directory not found
    }
}

void parseInput(char *input, char **args) {

    char *token = strtok(input, " \n");
    int i = 0;
    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL;  
}

void executeCommand(char **args) {
    
    pid_t pid = fork();
    
    if (pid == -1) {
        perror("fork failed");
        exit(1);
    }

    if (pid == 0) {
        // Child process
        printf("Child process created with PID: %d\n", getpid());
        
        if (execvp(args[0], args) == -1) {
            perror("execvp failed");
            exit(1);
        }
    } else {
         // Parent process
        printf("Parent process with PID: %d\n", getpid());
        waitpid(pid, NULL, 0);
        printf("Child process PID: %d completed\n", pid);
    }
}
void displayHelpCommand(){
    printf("Welcome to myshell\n");
    printf("Type command names and arguments, and hit enter\n");
    printf(" 1. cd    - Change directory\n");
    printf(" 2. ls    - List directory contents\n");
    printf(" 3. exit  - Exit the shell\n");
    printf(" 4. help  - Show this help message\n");
}
void builtInCommands(char **args) {

    if (strcmp(args[0], "exit") == 0) {
        exit(0); 
    } else if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            args[1] = getenv("HOME");
        }
        if(args[1] == NULL){
            perror("cd failed");
            return;
        }
        if (chdir(args[1]) != 0) {
                perror("cd failed");
        }
    } else if (strcmp(args[0], "help") == 0) {
        displayHelpCommand();
    } else {
        executeCommand(args);
    }
}
void IORedirection(char **args) {

    int inputredirection = 0;
    int outputredirection = 0;
    int inputFiledescriptor = 0, outputFiledescriptor = 0;
    char *inputFile = NULL, *outputFile = NULL;

   
    for (int i = 0; args[i] != NULL; i++) {
        
        if (strcmp(args[i], "<") == 0) {
            inputredirection = 1;
            inputFile = args[i + 1];
            args[i] = NULL;  
        } else if (strcmp(args[i], ">") == 0) {
            outputredirection = 1;
            outputFile = args[i + 1];
            args[i] = NULL;  
        }
    }

    pid_t pid = fork(); 
    if (pid == -1) {
        perror("fork failed");
        return;
    }

    if (pid == 0) {  // Child process
        
        if (inputredirection) {
            inputFiledescriptor = open(inputFile, O_RDONLY);
            if (inputFiledescriptor == -1) {
                perror("Input file open failed");
                exit(1);  
            }
            dup2(inputFiledescriptor, STDIN_FILENO);  // Redirect input
            close(inputFiledescriptor);
        }

        if (outputredirection) {
            outputFiledescriptor = open(outputFile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (outputFiledescriptor == -1) {
                perror("Output file open failed");
                exit(1);  // Exit the child process
            }
            dup2(outputFiledescriptor, STDOUT_FILENO);  // Redirect output
            close(outputFiledescriptor);
        }

        if (execvp(args[0], args) == -1) {
            perror("execvp failed");
            exit(1);  
        }
    } else {  // Parent process
        waitpid(pid, NULL, 0);
        printf("Child process PID: %d completed\n", pid);
    }
}
void processCommand(char *input) {
    
    char *args[TOKENS_SIZE];
    
    parseInput(input, args);

    if (args[0] == NULL) {
        return;  
    }
    
    for (int i = 0; args[i] != NULL; i++) {
        if (strcmp(args[i], "<") == 0 || strcmp(args[i], ">") == 0) {
            IORedirection(args);
            return;
        }
    }
    builtInCommands(args);
}
int main() {
    
    char input[INPUT_SIZE];
    Shell shell;
    intializeShell(&shell);
    while (1) {
        updateCurrentDirectory(&shell);
        fgets(input, sizeof(input), stdin);
        processCommand(input);
    }
    return 0;
}
