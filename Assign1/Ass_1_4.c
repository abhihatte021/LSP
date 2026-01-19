#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
  int iRet = 0;
  int mode = 0;
  struct stat sobj;

  /* Validate arguments */
  if (argc < 2)
  {
    printf("Usage: %s <filename>\n", argv[0]);
    return -1;
  }

  iRet = stat(argv[1], &sobj);

  if (iRet == 0)
  {
    printf("Size of file: %ld\n", sobj.st_size);
    printf("Inode number: %ld\n", sobj.st_ino);
    printf("Mode: %d\n", sobj.st_mode);
    printf("Hard links: %ld\n", sobj.st_nlink);
    if (S_ISBLK(sobj.st_mode))
    {
      printf("Device is Block Device\n");
    }
    else if (S_ISCHR(sobj.st_mode))
    {
      printf("Character device\n");
    }
    else if (S_ISDIR(sobj.st_mode))
    {
      printf("Directory File\n");
    }
    else if (S_ISREG(sobj.st_mode))
    {
      printf("Regular file\n");
    }
    else if (S_ISSOCK(sobj.st_mode))
    {
      printf("Socket File\n");
    }
    else if (S_ISFIFO(sobj.st_mode))
    {
      printf("Pipe File\n");
    }
    else if (S_ISLNK(sobj.st_mode))
    {
      printf("Symbolic Link           \n");
    }

    printf("Owner uid: %d\n", sobj.st_uid);
    printf("Owner gid: %d\n", sobj.st_gid);
    printf("Last access time: %ld\n", sobj.st_atime);
  }
  else
  {
    perror("Error: \n");
  }

  return 0;
}