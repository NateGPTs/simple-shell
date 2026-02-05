#include <linux/limits.h>
#include <stdatomic.h>
#include  <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#define MAX_INP 100
#define MAX_ARGS 100




int main(void) {

  
  while(1) {

    printf("> ");
    char* delim = " ";
    char* args[MAX_ARGS];
    char buf[MAX_INP];
    
    
    // receive all input
    // Apparently fgets leaves \n in buffer.
    fgets(buf, MAX_INP - 1, stdin);

    // Strip the new line.
    buf[strcspn(buf, "\n")] = '\0';
    

    // parsing with strtok.
    char* tok = strtok(buf, delim);
    int count = 0;
    while(tok && count < MAX_ARGS) {
      args[count] = tok;
      tok = strtok(NULL, delim);
      count++;
    }
    args[count] = NULL;

    // If user only presses enter once.
    if(count == 0) {
      continue;
    }

    /*

      Processing the programs and stuff.
    
    */
    pid_t pid;
    pid = fork();
    if(pid == 0) {
      execvp(args[0], args);
      
    } else {
      waitpid(pid, NULL, 0);
    }
    
    
    
  }

  return 0;

  
}
