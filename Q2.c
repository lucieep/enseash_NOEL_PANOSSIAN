#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_LEN 256
#define WELCOME_MSG "Bienvenue dans le Shell ENSEA! \nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "

/* Displays a string on stdout */
static void write_msg(const char *msg){
    size_t len=strnlen(msg, MAX_LEN);

    if (write(STDOUT_FILENO, msg, len)==-1){
        perror("write");
        exit(EXIT_FAILURE);
    }
}

/* Main shell loop: reads a command, runs it in a child process, and waits for it */
int main(void){
    char cmd[MAX_LEN];
    ssize_t nb_read;
    pid_t pid;
    int status;

    write_msg(WELCOME_MSG);

    while (1){
        write_msg(PROMPT);

        nb_read=read(STDIN_FILENO, cmd, MAX_LEN-1);
        if (nb_read<=0){
            break;
        }

        cmd[nb_read-1]='\0';
        if (cmd[0]=='\0'){
            continue;
        }

        pid=fork();
        if (pid==-1){
            perror("fork");
            exit(EXIT_FAILURE);
        }

        if (pid==0){
            execlp(cmd, cmd, (char *)NULL);
            perror("exec");
            exit(EXIT_FAILURE);
        }
        wait(&status);
    }
    return EXIT_SUCCESS;
}
