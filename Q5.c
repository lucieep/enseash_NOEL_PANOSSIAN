#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define MAX_LEN 256
#define WELCOME_MSG "Bienvenue dans le Shell ENSEA! \nPour quitter, tapez 'exit'.\n"
#define BYE_MSG "Bye bye...\n"
#define PROMPT "enseash % "
#define PROMPT_EXIT_FMT "enseash [exit:%d|%lldms] %% "
#define PROMPT_SIGN_FMT "enseash [sign:%d|%lldms] %% "
#define EXIT_CMD "exit"
#define EXIT_CMD_LEN 4
#define MS_PER_SEC 1000LL
#define NS_PER_MS 1000000LL

/* Displays a string on stdout */
static void write_msg(const char *msg){
    size_t len=strnlen(msg, MAX_LEN);
    if (write(STDOUT_FILENO, msg, len)==-1){
        perror("write");
        exit(EXIT_FAILURE);
    }
}

/* Computes elapsed time in milliseconds between two monotonic timestamps */
static long long elapsed_ms(struct timespec start, struct timespec end){
    return (long long)(end.tv_sec-start.tv_sec)*MS_PER_SEC+
           (long long)(end.tv_nsec-start.tv_nsec)/NS_PER_MS;
}

/* Main shell loop: reads commands, tracks exit status/signal and execution time */
int main(void){
    char cmd[MAX_LEN];
    char prompt[MAX_LEN];
    ssize_t nb_read;
    pid_t pid;
    int status;
    struct timespec t_start;
    struct timespec t_end;
    long long duration_ms;

    snprintf(prompt, MAX_LEN, "%s", PROMPT);
    write_msg(WELCOME_MSG);

    while (1){
        write_msg(prompt);
        nb_read=read(STDIN_FILENO, cmd, MAX_LEN-1);
        if (nb_read<=0){
            write_msg(BYE_MSG);
            break;
        }
        cmd[nb_read-1]='\0';
        if (cmd[0]=='\0'){
            continue;
        }
        if (strncmp(cmd, EXIT_CMD, EXIT_CMD_LEN)==0 && cmd[EXIT_CMD_LEN]=='\0'){
            write_msg(BYE_MSG);
            break;
        }
        if (clock_gettime(CLOCK_MONOTONIC, &t_start)==-1){
            perror("clock_gettime");
            exit(EXIT_FAILURE);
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
        if (clock_gettime(CLOCK_MONOTONIC, &t_end)==-1){
            perror("clock_gettime");
            exit(EXIT_FAILURE);
        }
        duration_ms=elapsed_ms(t_start, t_end);
        if (WIFEXITED(status)){
            snprintf(prompt, MAX_LEN, PROMPT_EXIT_FMT, WEXITSTATUS(status), duration_ms);
        } else if (WIFSIGNALED(status)){
            snprintf(prompt, MAX_LEN, PROMPT_SIGN_FMT, WTERMSIG(status), duration_ms);
        }
    }
    return EXIT_SUCCESS;
}
