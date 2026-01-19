#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/syscall.h> 
#include <unistd.h>

int main(int argc, char *argv[])
{
  DIR *dirp;
  struct dirent *dobj;

  if (argv < 2)
  {
    printf("Usage: %s <filename> <Directory Name>\n", argv[0]);
    return -1;
  }

  dirp = opendir(argv[1]);
  dobj = readdir(dirp);

  printf("%s\n", dobj->d_name);


  return 0;
}