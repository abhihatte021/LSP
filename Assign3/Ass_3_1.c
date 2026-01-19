#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char *argv[])
{
  int fds = 0, fdd = 0;
  char buffer[1024] = {0};
  int iRet1 = 0,iRet2 = 0;
  if (argc < 3)
  {
    printf("Usage: %s <source file Name> <destination file Name>\n", argv[0]);
    return -1;
  }

  fds = open(argv[1], O_RDONLY);

  fdd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0777);
  iRet1 = read(fds, buffer, sizeof(buffer));
  while (iRet1 > 0)
  {
    printf("%s\n", buffer); 
    printf("size of buffer: %d\n", iRet1);
    iRet2 = write(fdd, buffer, iRet1);
    if (iRet2 == -1)
    {
      perror("While writting: ");
      return -1;
    }
    iRet1 = read(fds, buffer, sizeof(buffer));
  }
  close(fds);
  close(fdd);

  return 0;
}