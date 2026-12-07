#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_MSG_LEN 256
#define WELCOME_MSG "Bienvenue dans le Shell ENSEA! \nPour quitter, taper 'exit'.\n"
#define PROMPT "enseash %"

void write_str(const char *str){
  size_t len=strnlen(str, MAX_MSG_LEN);
  if (write(STDOUT_FILENO, str, len)==-1){
    perror("write");
    exit(EXIT_FAILURE);
  }
}

int main(void){
  write_str(WELCOME_MSG);
  write_str(PROMPT);
  return EXIT_SUCCESS;
}
