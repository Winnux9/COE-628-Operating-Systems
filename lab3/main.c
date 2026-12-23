/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   main.c
 * Author: Winnux Ocampo
 *
 * Created on January 28, 2026, 10:35 AM
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 100
#define MAX_ARGS 20

int main(int argc, char** argv) {
    
    char inputLine[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];
    int flag;

    while (true) {
        printf("Your command> ");

        // Reading the input
        int ch, i = 0;
        flag = 0;
        
        while ((ch = getchar()) != '\n') {
            if (i < MAX_LINE_LENGTH - 1) {
                inputLine[i++] = ch;
            }
        }
        // Replace last line with end character
        inputLine[i] = '\0';
        
        
        
        // Check for ampersand at the very end of the line and if any spaces before parsing
        if (inputLine[i-1] == '&') {
            if (inputLine[i-2] == ' ') {
                fprintf(stderr,"Warning, space detected before '&'.");
                return 1;
            }
            flag = 1;
            inputLine[i-1] = '\0';
        }
        
        // Check for exit to end shell
        if (strcmp(inputLine, "exit") == 0) {
            break;
        }
        
        
        
        // Line Parser Input
        int arg_count = 0;
        char *token = strtok(inputLine, " ");
        while (token != NULL) {
            args[arg_count++] = token;
            token = strtok(NULL, " ");
        }
        args[arg_count] = NULL;
        
        
        
        // Using fork(), execvp(), and wait()
        pid_t pid = fork();

        if (pid == -1) {
            perror("fork failed");
            exit(EXIT_FAILURE);
        } else if (pid == 0) {
            // Child process
                //printf("Child being run. \n");
                execvp(args[0], args);
                perror("execvp failed");
                exit(EXIT_FAILURE);
        } else {
            // Parent process
            if (flag == 0) {
                //printf("Parent being run. \n");
                waitpid(pid, NULL, 0);
            }
        }
        
    }
    return 0;
}
