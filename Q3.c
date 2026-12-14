#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_LEN 256
#define WELCOME_MSG "Bienvenue dans le Shell ENSEA! \nPour quitter, tapez 'exit'.\n"
#define BYE_MSG "Bye bye...\n"
#define PROMPT "enseash %"
#define EXIT_CMD "exit"
#define EXIT_CMD_LEN 4


static void write_msg(const char *msg){
    size_t len=strnlen(msg, MAX_LEN);
    if (write(STDOUT_FILENO, msg, len)==-1){
        perror("write");
        exit(EXIT_FAILURE);
    }
}

int main(void){
    char cmd[MAX_LEN];
    ssize_t nb_read;
    pid_t pid;
    int status;

    write_msg(WELCOME_MSG);

    while (1){
        write_msg(PROMPT);
        nb_read=read(STDIN_FILENO, cmd, MAX_LEN-1);
        /* 'exit' command */
        if (nb_read<=0){
            write_msg(BYE_MSG);
            return EXIT_SUCCESS;
        }

        cmd[nb_read-1]='\0';
        if (cmd[0]=='\0'){
            continue;
        }
        if (strncmp(cmd, EXIT_CMD, EXIT_CMD_LEN)==0 && cmd[EXIT_CMD_LEN]=='\0'){
            write_msg(BYE_MSG);
            return EXIT_SUCCESS;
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
