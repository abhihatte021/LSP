#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
  int fd = 0;

  /* Validate arguments */
  if (argc < 2)
  {
    printf("Usage: %s <filename>\n", argv[0]);
    return -1;
  }

  fd = open(argv[1], O_CREAT | O_WRONLY, 0777);

  if (fd == -1)
  {
    printf("Using strerror(errno) = Error opening file: %s\n", strerror(errno));
    perror("Using perror = Error opening file: ");
    return -1;
  }
  printf("File opened successfully with fd: %d\n", fd);

  close(fd);
  return 0;
}