#include  <stdio.h>
#include  <sys/types.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <iostream>
#include <signal.h>
using namespace std;
#include <vector>

#define MAX_INPUT_SIZE 1024
#define MAX_TOKEN_SIZE 64
#define MAX_NUM_TOKENS 64

char **tokenize(char *line)
{
  char **tokens = (char **)malloc(MAX_NUM_TOKENS * sizeof(char *));
  char *token = (char *)malloc(MAX_TOKEN_SIZE * sizeof(char));
  int i, tokenIndex = 0, tokenNo = 0;

  for(i =0; i < strlen(line); i++){

    char readChar = line[i];

    if (readChar == ' ' || readChar == '\n' || readChar == '\t'){
        token[tokenIndex] = '\0';
        if (tokenIndex != 0){
            tokens[tokenNo] = (char*)malloc(MAX_TOKEN_SIZE*sizeof(char));
            strcpy(tokens[tokenNo++], token);
	        tokenIndex = 0; 
      }
    } 
    else {
        token[tokenIndex++] = readChar;
    }
  }
 
  free(token);
  tokens[tokenNo] = NULL ;
  return tokens;
}
// Function to check for finished background processes
void check_for_children(){
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        printf("Shell: Background process %d finished\n", pid);
        fflush(stdout);
    }
}

int foreground_process = 0; // Global variable to track foreground process id  
void sigint_handler(int s) {
    // do nothing in the shell itself
    if(foreground_process > 0) {
        // If a foreground process is running, we can handle Ctrl+C here
        kill(foreground_process, SIGINT); // Send SIGINT to the foreground process
        printf("\n");
        return;
    }
    // If no foreground process, just print a message
    printf("\nCaught Ctrl+C! Type 'exit' to quit shell\n");
    char cwd[PATH_MAX];
    // Get current working directory for prompt
    if (getcwd(cwd, sizeof(cwd)) == NULL) {
            perror("getcwd");
            strcpy(cwd, "?");
        }
    printf("%s $ ", cwd);
    fflush(stdout);
}

int main() {
    signal(SIGINT, sigint_handler);
    char input[MAX_INPUT];
    char cwd[PATH_MAX];
    
    vector<pid_t> background_processes; // Vector to store background process PIDs
    int background_count = 0; // Count of background processes  

    while (1) {
        check_for_children();
        // Get and display current working directory as prompt
        if (getcwd(cwd, sizeof(cwd)) == NULL) {
            perror("getcwd");
            strcpy(cwd, "?");
        }
        printf("%s $ ", cwd);

        // Read command from user
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\n");
            break; // Exit on Ctrl+D
        }

        // Ignore empty commands
        if (strcmp(input, "\n") == 0) {
            continue;
        }

        // Tokenize the input (use your own tokenize() function here)
        char **tokens = tokenize(input); // You already have this
        if (tokens[0] == NULL) {
            free(tokens);
            continue;
        }

        // Handle "cd" command in parent
        if (strcmp(tokens[0], "cd") == 0) {
            if (tokens[1] == NULL || tokens[2] != NULL) {
                fprintf(stderr, "cd: Invalid number of arguments\n");
            } 
            else {
                if (chdir(tokens[1]) != 0) {
                    perror("cd");
                }
            }
            free(tokens);
            continue;
        }
        if(strcmp(tokens[0],"exit")==0){
            for(int i=0;i<background_count;i++){
                kill(background_processes[i],SIGTERM);
            }
            free(tokens);
            break; // Exit the shell
        }
        // Handle background execution with '&'
        int background = 0;     
        int i;
        for (i = 0; tokens[i] != NULL; i++) {
            if (strcmp(tokens[i], "&") == 0) {
                background = 1;
                tokens[i] = NULL; // Remove the '&' token from tokens
                break;
            }
        }       

        // Create child process to run other commands
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            free(tokens);
            continue;
        }

        if (pid == 0) {
            // Child: execute command
            if(background){
                setpgid(0, 0); // Set the process group ID to the child's PID
            }
            execvp(tokens[0], tokens);
            // If execvp returns, it failed
            fprintf(stderr, "%s: command not found or failed to execute\n", tokens[0]);
            exit(1);
        } 
        else {

            if(background){
                background_processes.push_back(pid);
                background_count++;
                printf("Shell: Background process started with PID %d\n", pid);

            }
            // Parent: wait for child to finish
            else{
                int status;
                foreground_process = pid; // Set the foreground process ID  
                waitpid(pid, &status, 0);
                foreground_process = 0; // Reset foreground process ID

                // Print child's exit status if non-zero
                if (WIFEXITED(status)) {
                    int exit_code = WEXITSTATUS(status);
                    if (exit_code != 0) {
                        printf("EXITSTATUS: %d\n", exit_code);
                    }
                }
            }
        }

        free(tokens);
    }

    return 0;
}


