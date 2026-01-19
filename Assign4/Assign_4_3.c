#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
  int fd1 = 0, fd2 = 0;
  int iRet = 0,iRet2 = 0;
  char buffer[1024] = {0};
  int offset = 0;

  /* Validate arguments */
  if (argc < 3)
  {
    printf("Usage: %s <Source filename> <Destination filename>\n", argv[0]);
    return -1;
  }

  fd1 = open(argv[1],  O_RDONLY);

  if (fd1 == -1)
  {
    printf("Source File = Error opening file: %s\n", strerror(errno));
    return -1;
  }
  printf("Source File opened successfully with fd: %d\n", fd1);

  fd2 = open(argv[2], O_CREAT | O_WRONLY, 0777);

  if (fd2 == -1)
  {
    printf("Destination File = Error opening file: %s\n", strerror(errno));
    return -1;
  }
  printf("Destination File opened successfully with fd: %d\n", fd2);
  
  iRet = pread(fd1, buffer, sizeof(buffer),0);
  // pread();

  while(iRet > 0)
  {
    printf("iRet = %d\n", iRet);
    printf("%s\n", buffer);
    iRet2 = pwrite(fd2,buffer, iRet, offset);
    if(iRet2 == -1)
    {
      perror("While writting:");
      return -1;
    }
    offset = offset + iRet2;
    iRet = pread(fd1, buffer, sizeof(buffer), offset);
  }


  close(fd2);
  return 0;
}