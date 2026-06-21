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

    if (command[0]=='e' && command[1]=='c' && command[2]=='h' && command[3]=='o' && command[4]==' ')
    {
      printf("%s\n", command+5);
      continue;
    }

    if (strcmp(command, "exit") == 0)
    {
      exit(0);
    }
    printf("%s: command not found\n", command);



  }
  return 0;
}
