#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
  int iRet = 0;
  int mode = 0;

  /* Validate arguments */
  if (argc < 3)
  {
    printf("Usage: %s <filename> <mode>\n", argv[0]);
    return -1;
  }

  if (strcmp(argv[2],"R") == 0)
  {
    mode = O_RDONLY;
  }
  else if (strcmp(argv[2],"W") == 0)
  {
    mode = O_WRONLY;
  }
  else if (strcmp(argv[2],"RW") == 0)
  {
    mode = O_RDWR;
  }
  else if (strcmp(argv[2],"A") == 0)
  {
    mode = O_CREAT | O_APPEND;
  }

  iRet = access(argv[1], mode);

  if(iRet == 0)
  {
    printf("All requested permission are granted\n");
  }
  else
  {
    perror("This permission is not granted\n");
  }

  
  return 0;
}