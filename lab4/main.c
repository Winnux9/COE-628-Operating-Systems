/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   main.c
 * Author: Winnux Ocampo
 *
 * Created on February 2, 2026, 2:25 PM
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
//#include <sys/types.h>
//#include <stdbool.h>

#define MAX_LINE_LENGTH 100
#define MAX_ARGS 20

/*
 * 
 */

// Parses for multiple strings
void parsing(char *str, char *args[]) {
    int arg_count = 0;
    char *token = strtok(str, " \n");
    while (token != NULL) {
        args[arg_count++] = token;
        token = strtok(NULL, " \n");
    }
    args[arg_count] = NULL;
}



int main(int argc, char** argv) {
    
    char inputLine[MAX_LINE_LENGTH];
    char *findPipe;
    
    char *parent_args[MAX_ARGS], *child_args[MAX_ARGS];
    char *parent_str, *child_str;

    // Read a line from stdin
    printf("Your command> ");
    fgets(inputLine, MAX_LINE_LENGTH, stdin);
    
    // Find the pipe symbol and split into parent and child commands/strings
    findPipe = strchr(inputLine, '|');
    if (findPipe == NULL) {
        fprintf(stderr,"No Pipe Found or invalid input");
        exit(EXIT_FAILURE);
    }

    parent_str = strtok(inputLine, "|");
    child_str = strtok(NULL, "|"); 
    
    // Parse both parent and child
    parsing(parent_str, parent_args);
    parsing(child_str, child_args);
    
    
    
    int pipefd[2];
    pid_t pidParent, pidChild;
    
    // Create a pipe
    if (pipe(pipefd) == -1) {
        perror("Error in creating pipe");
        exit(EXIT_FAILURE);
    }

    // Fork for parent
    pidParent = fork();
    if (pidParent == -1) {
        perror("fork failed");
        exit(EXIT_FAILURE);
        
    } else if (pidParent == 0) {
        
        // Parent redirects its stdout to the pipe input and close unused pipes
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[0]);
        close(pipefd[1]);
        
        execvp(parent_args[0], parent_args);
        perror("execvp parent error");
        exit(EXIT_FAILURE);
    } else {
        
        // Fork for child
        pidChild = fork();
        if (pidChild == -1) {
            perror("fork failed");
            exit(EXIT_FAILURE);
            
        }else if (pidChild == 0) {
            
            // Child redirect its stdin from the pipe output and close unused pipes
            dup2(pipefd[0], STDIN_FILENO);
            close(pipefd[0]);
            close(pipefd[1]);
            
            execvp(child_args[0], child_args);
            perror("execvp child error");
            exit(EXIT_FAILURE);
        } else {
            
            // Close pipe and wait for parent and child
            close(pipefd[0]);
            close(pipefd[1]);
            waitpid(pidParent, NULL, 0);
            waitpid(pidChild, NULL, 0);
        }
        
    }

    return 0;
}
