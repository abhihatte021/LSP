#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/types.h>
#include <string.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
  DIR *dobj;
  struct dirent *dirobj;
  struct stat sobj;
  int iRet = 0, cntr = 0;
  char path[256] = {0};

  if (argc < 2)
  {
    printf("Usage: %s <Directory name>\n", argv[0]);
    return -1;
  }

  dobj = opendir(argv[1]);
  if (dobj == NULL)
  {
    perror("Error opening directory:");
    return -1;
  }
  // dirobj = readdir(dobj);
  // if (dirobj == NULL)
  // {
  //   perror("Error reading directory:");
  //   return -1;
  // }

  while (dirobj = readdir(dobj))
  {
    if (dirobj->d_type == DT_REG)
    {
      sprintf(path, "%s/%s", argv[1], dirobj->d_name);
      printf("File name: %s\n", path);
      printf("size = %d\n", sobj.st_size);
      iRet = stat(path,&sobj);
      if(iRet == -1)
      {
        perror("Error:");
        // return -1;
      }

      if(sobj.st_size == 0)
      {
        printf("Delected File name: %s\n", dirobj->d_name);
        unlink(path);
        cntr++;
      }      
    }

    // dirobj = readdir(dobj);
  }

  return 0;
}