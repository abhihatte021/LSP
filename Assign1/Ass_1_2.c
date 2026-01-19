#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
  int fd = 0;
  int mode = 0;

  /* Validate arguments */
  if (argc < 3)
  {
    printf("Usage: %s <filename> <mode>\n", argv[0]);
    return -1;
  }
  for(int i =0; i<argc; i++)
  {
    printf("%s\n", argv[i]);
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

  fd = open(argv[1], mode, 0777);

  if (fd == -1)
  {
    // printf("Using strerror(errno) = Error opening file: %s\n", strerror(errno));
    perror("Error opening file: ");
    return -1;
  }
  printf("File opened successfully with fd: %d\n", fd);

  close(fd);
  return 0;
}