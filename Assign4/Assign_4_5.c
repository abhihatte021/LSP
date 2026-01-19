#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
  int fd = 0, iRet = 0;
  char ch = '\0';

  if (argc < 2)
  {
    printf("Usage: %s <Filename> \n", argv[0]);
    return -1;
  }

  fd = open(argv[1], O_RDONLY);

  iRet = lseek(fd, 0, SEEK_END);
  if (iRet == -1)
  {
    perror("lseek:");
    close(fd);
    return -1;
  }

  for (int i = iRet-1; i >= 0; i--)
  {
    lseek(fd, i, SEEK_SET);
    if (read(fd, &ch, 1) != 1)
    {
      printf("i =%d ", i);
      perror("read");
      break;
    }
    printf("%c", ch);
  }
  printf("\n");

  close(fd);
  return 0;
}