#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_LEN 256
#define WELCOME_MSG "Bienvenue dans le Shell ENSEA! \nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash %"
#define PROMPT_EXIT "enseash [exit:%d] %%"
#define PROMPT_SIGN "enseash [sign:%d] %%"
#define EXIT_CMD "exit"
#define EXIT_CMD_LEN 4

static void write_msg(const char *msg){
    size_t len=strnlen(msg, MAX_LEN);
    if (write(STDOUT_FILENO, msg, len)==-1){
        perror("write");
        exit(EXIT_FAILURE);
    }
}

/* Reads commands, tracks exit status/signal and execution time */
int main(void){
    char cmd[MAX_LEN];
    char prompt[MAX_LEN];
    ssize_t nb_read;
    pid_t pid;
    int status;

    snprintf(prompt, MAX_LEN, "%s", PROMPT);
    write_msg(WELCOME_MSG);

    while (1){
        write_msg(prompt);
        nb_read=read(STDIN_FILENO, cmd, MAX_LEN-1);
        if (nb_read<=0){
            break;
        }
        cmd[nb_read-1]='\0';
        if (cmd[0]=='\0'){
            continue;
        }
        if (strncmp(cmd, EXIT_CMD, EXIT_CMD_LEN)==0 && cmd[EXIT_CMD_LEN]=='\0'){
            break;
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
        if (wait(&status)==-1){
            perror("wait");
            exit(EXIT_FAILURE);
        }
        if (WIFEXITED(status)){
            snprintf(prompt, MAX_LEN, PROMPT_EXIT, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)){
            snprintf(prompt, MAX_LEN, PROMPT_SIGN, WTERMSIG(status));
        }
    }
    return EXIT_SUCCESS;
}
