#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define MAX_LEN 256
#define MAX_ARGS 64
#define DELIMS " \t\r\n"
#define WELCOME_MSG "Bienvenue dans le Shell ENSEA! \nPour quitter, tapez 'exit'.\n"
#define BYE_MSG "Bye bye...\n"
#define PROMPT "enseash % "
#define PROMPT_EXIT "enseash [exit:%d|%lldms] %% "
#define PROMPT_SIGN "enseash [sign:%d|%lldms] %% "
#define EXIT_CMD "exit"
#define EXIT_CMD_LEN 4
#define MS_PER_SEC 1000LL
#define NS_PER_MS 1000000LL

static void write_msg(const char *msg){
    size_t len=strnlen(msg, MAX_LEN);
    if (write(STDOUT_FILENO, msg, len)==-1){
        perror("write");
        exit(EXIT_FAILURE);
    }
}

static long long elapsed_ms(struct timespec start, struct timespec end){
    return (long long)(end.tv_sec-start.tv_sec)*MS_PER_SEC+
           (long long)(end.tv_nsec-start.tv_nsec)/NS_PER_MS;
}

static int parse_args(char *line, char *argv[MAX_ARGS]){
    int argc=0;
    char *saveptr=NULL;
    char *token=strtok_r(line, DELIMS, &saveptr);

    while (token!=NULL && argc<MAX_ARGS-1){
        argv[argc++]=token;
        token=strtok_r(NULL, DELIMS, &saveptr);
    }
    argv[argc]=NULL;
    return argc;
}

int main(void){
    char cmd[MAX_LEN];
    char prompt[MAX_LEN];
    char *argv[MAX_ARGS];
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
        cmd[nb_read]='\0';
        if (parse_args(cmd, argv)==0){
            continue;
        }
        if (strncmp(argv[0], EXIT_CMD, EXIT_CMD_LEN)==0 && argv[0][EXIT_CMD_LEN]=='\0'){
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
            char **args=argv;

            for (int i=0; argv[i]!=NULL; i++){
                if (strcmp(argv[i], "|")==0){
                    argv[i]=NULL;
                    int fd[2];
                    if (pipe(fd)==-1){
                        perror("pipe");
                        exit(EXIT_FAILURE);
                    }
                    pid_t left=fork();
                    if (left==-1){
                        perror("fork");
                        exit(EXIT_FAILURE);
                    }
                    if (left==0){
                        dup2(fd[1], STDOUT_FILENO); /*left writes in the pipe*/
                    } else {
                        dup2(fd[0], STDIN_FILENO);  /*right reads from the pipe*/
                        args=&argv[i+1];
                    }
                    close(fd[0]);
                    close(fd[1]);
                    break;
                }
            }

            for (int i=0; args[i]!=NULL; i++){
                if (strcmp(args[i], "<")==0 && args[i+1]!=NULL){
                    int fd=open(args[i+1], O_RDONLY);
                    if (fd==-1){
                        perror("open");
                        exit(EXIT_FAILURE);
                    }
                    dup2(fd, STDIN_FILENO);
                    close(fd);
                    args[i]=NULL;
                } else if (strcmp(args[i], ">")==0 && args[i+1]!=NULL){
                    int fd=open(args[i+1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
                    if (fd==-1){
                        perror("open");
                        exit(EXIT_FAILURE);
                    }
                    dup2(fd, STDOUT_FILENO);
                    close(fd);
                    args[i]=NULL;
                }
            }
            execvp(args[0], args);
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
            snprintf(prompt, MAX_LEN, PROMPT_EXIT, WEXITSTATUS(status), duration_ms);
        } else if (WIFSIGNALED(status)){
            snprintf(prompt, MAX_LEN, PROMPT_SIGN, WTERMSIG(status), duration_ms);
        }
    }
    return EXIT_SUCCESS;
}

