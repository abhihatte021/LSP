#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
  int iRet = 0, size = 0;
  int fd = 0;
  char buffer[1024] = {'0'};
 

  /* Validate arguments */
  if (argc < 2)
  {
    printf("Usage: %s <filename>\n", argv[0]);
    return -1;
  }

  fd = open(argv[1], O_RDONLY);

  if(fd == -1)
  {
    perror("Error:");
    return -1;
  }

  memset(buffer,0,1024);
  while (read(fd,buffer,1024) > 0)
  {
    printf("Data: %s\n", buffer);
    memset(buffer,0,1024);
  }
  
  return 0;
}