#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
  int fd1 = 0, fd2 = 0;
  int iRet = 0, iRet2 = 0;
  char buffer[1024] = {0};
  int offset = 0;
  // int fd[argc] = {0};

  // /* Validate arguments */
  // if (argc < 3)
  // {
  //   printf("Usage: %s <Source filename> <Destination filename>\n", argv[0]);
  //   return -1;
  // }

  fd1 = open(argv[1], O_CREAT | O_WRONLY, 0777);

  if (fd1 == -1)
  {
    printf("Output File = Error opening file: %s\n", strerror(errno));
    return -1;
  }
  printf("Output File opened successfully with fd: %d\n", fd1);

  for (int i = 1; i < argc; i++)
  {
    // printf("%s ", argv[i]);
    fd2 = open(argv[i], O_RDONLY);

    if (fd2 == -1)
    {
      printf("Input File%d = Error opening file: %s\n", i, strerror(errno));
      return -1;
    }
    printf("Input File%d opened successfully with fd: %d\n", i, fd2);

    iRet = read(fd2, buffer, sizeof(buffer));

    while (iRet > 0)
    {
      // printf("iRet = %d\n", iRet);
      // printf("%s\n", buffer);
      iRet2 = write(fd1, buffer, iRet);
      if (iRet2 == -1)
      {
        perror("While writting:");
        return -1;
      }
      iRet = read(fd2, buffer, sizeof(buffer));
    }
    close(fd2);
  }
  printf("\n");

  
  close(fd1);
  return 0;
}