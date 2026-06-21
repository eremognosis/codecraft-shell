#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  setbuf(stdout, NULL);


  while (true)
  {
    printf("$ ");
    char command[1024];
    fgets(command, sizeof(command), stdin);

    command[strlen(command)-1]='\0';
    
    if (strcmp(command, "exit") == 0)
    {
      exit(0);
    }
    printf("%s: command not found\n", command);



  }
  return 0;
}
