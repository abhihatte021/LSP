#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
  int iRet = 0, size = 0;;
  int fd = 0;
  char buffer[1024] = {'0'};
 

  /* Validate arguments */
  if (argc < 3)
  {
    printf("Usage: %s <filename> <number of bytes to read>\n", argv[0]);
    return -1;
  }

  size = atoi(argv[2]);

  fd = open(argv[1], O_RDONLY);

  if(fd == -1)
  {
    perror("Error:");
    return -1;
  }
  
  iRet = read(fd,buffer,size);
  if(iRet == -1)
  {
    perror("Error: ");
    return -1;
  }

  printf("%d bytes read\nData: %s\n",iRet, buffer);

  return 0;
}