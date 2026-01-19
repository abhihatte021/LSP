#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
  int iRet = 0;
  int fd = 0; 

  /* Validate arguments */
  if (argc < 3)
  {
    printf("Usage: %s <filename> <string>\n", argv[0]);
    return -1;
  }

  fd = open(argv[1], O_WRONLY | O_APPEND);

  if(fd == -1)
  {
    perror("Error:");
    return -1;
  }

  iRet = write(fd,argv[2],sizeof(argv[2]));
  if(iRet == -1)
  {
    perror("Error:");
    return -1;
  }

  printf("%d bytes written in file\n", iRet);
  
  return 0;
}