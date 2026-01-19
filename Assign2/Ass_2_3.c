#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char *argv[])
{
  DIR *dirp;
  struct dirent *dobj;

  if (argc < 2)
  {
    printf("Usage: %s <filename> <Directory Name>\n", argv[0]);
    return -1;
  }

  dirp = opendir(argv[1]);
  // dobj = readdir(dirp);

  // while (dobj != NULL)
  // {
  //   if ((strcmp(dobj->d_name, ".") == 0) || (strcmp(dobj->d_name, "..") == 0))
  //   {
  //   }
  //   else
  //   {
  //     printf("%s\n", dobj->d_name);
  //   }
  //   dobj = readdir(dirp);
  // }

  while ((dobj = readdir(dirp)))
  {
    if ((strcmp(dobj->d_name, ".") == 0) || (strcmp(dobj->d_name, "..") == 0))
    {
      continue;
    }
    printf("%s\n", dobj->d_name);

  }

  return 0;
}