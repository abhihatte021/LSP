#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/types.h>
#include <string.h>

int main(int argc, char *argv[])
{
  DIR *dobj;
  struct dirent *dirobj;
  int fd = 0;

  if (argc < 3)
  {
    printf("Usage: %s <Directory name> <File Name>\n", argv[0]);
    return -1;
  }

  dobj = opendir(argv[1]);
  if (dobj == NULL)
  {
    perror("Error opening directory:");
    return -1;
  }
  dirobj = readdir(dobj);
  if (dirobj == NULL)
  {
    perror("Error reading directory:");
    return -1;
  }

  while (dirobj)
  {
    // printf("File name: %s\n", dirobj->d_name);
    if (strcmp(dirobj->d_name, argv[2]) == 0)
    {
      printf("File Exist in this directory\n");
      printf("File name: %s\n", dirobj->d_name);
      break;
    }

    dirobj = readdir(dobj);
  }

  return 0;
}