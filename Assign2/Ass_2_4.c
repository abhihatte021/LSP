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
  //   // if ((strcmp(dobj->d_name, ".") == 0) || (strcmp(dobj->d_name, "..") == 0))
  //   // {
  //   // }
  //   // else
  //   // {
  //     printf("%s\n", dobj->d_name);
  //   // }
  //   dobj = readdir(dirp);
  // }

  while ((dobj = readdir(dirp)))
  {
    // printf("%s\n", dobj->d_name);
    printf("File type of %s is: ", dobj->d_name);

    switch (dobj->d_type)
    {
    case DT_REG:
      printf("Regular\n");
      break;
    case DT_DIR:
      printf("Directory\n");
      break;
    case DT_LNK:
      printf("Link\n");
      break;
    case DT_FIFO:
      printf("FIFO\n");
      break;
    case DT_SOCK:
      printf("Socket\n");
      break;
    case DT_CHR:
      printf("Char Device\n");
      break;
    case DT_BLK:
      printf("Block Device\n");
      break;
    case DT_UNKNOWN:
      printf("Unknown\n");
      break;
    default:
      printf("Other\n");
    }
  }
  return 0;
}