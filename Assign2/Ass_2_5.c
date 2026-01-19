#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
  DIR *dirp;
  struct stat sobj;
  struct dirent *dobj;
  long int size = 0, max_size = 0;
  char mx_file_name[512] = {0};

  if (argc < 2)
  {
    printf("Usage: %s <filename> <Directory Name>\n", argv[0]);
    return -1;
  }

  dirp = opendir(argv[1]);

  while ((dobj = readdir(dirp)))
  {
    if ((strcmp(dobj->d_name, ".") == 0) || (strcmp(dobj->d_name, "..") == 0))
    {
      continue;
    }
    printf("%s\n", dobj->d_name);
    stat(dobj->d_name, &sobj);
    printf("size of %s is %ld\n", dobj->d_name, sobj.st_size);
    max_size = sobj.st_size;
    if(sobj.st_size > size)
    {
      strcpy(mx_file_name,dobj->d_name);
      max_size = sobj.st_size;
    }
  }

  printf("biggest file is: %s and its size is: %ld\n", mx_file_name, max_size);  

  return 0;
}