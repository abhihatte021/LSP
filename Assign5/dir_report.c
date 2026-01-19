#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>
void traversal(char *dirname);
static int spaces = 0;
static __uint32_t total_size  = 0, max_size = 0;
char large_file_name[256] = {0};
int directory_cnt = 0;
int file_cnt = 0;

int main(int argc, char *argv[])
{
  /* Validate arguments */
  if (argc < 2)
  {
    printf("Usage: %s <Directory Path>\n", argv[0]);
    return -1;
  }

  traversal(argv[1]);
  printf("Total Files: %d\n", file_cnt);
  printf("Total Dirs: %d\n", directory_cnt);
  printf("Total Size: %d\n", total_size);
  printf("Max Size: %d\n", max_size);
  printf("Largest File Name: %s\n", large_file_name);

  return 0;
}

void traversal(char *dirname)
{
  DIR *dobj = NULL;
  struct dirent *dirobj;
  struct stat sobj;
  char path[256];
  char dir_path[256];
  int iRet = 0;
  char *time_str;

  // printf("%s\n", dirname);

  dobj = opendir(dirname);
  if (dobj == NULL)
  {
    perror("opendir:");
    return -1;
  }

  // dirobj;
  while ((dirobj = readdir(dobj)) != NULL)
  {
    if ((strcmp(dirobj->d_name, ".") == 0) || (strcmp(dirobj->d_name, "..") == 0))
    {
      continue;
    }
    sprintf(path, "%s/%s", dirname, dirobj->d_name);
    // printf("Path: %s\n", path);

    iRet = stat(path, &sobj);
    if (iRet == -1)
    {
      perror("stat:");
    }
    for(int i = 0; i < spaces; i++)
    {
      putchar(' ');
    }
    printf(" %s ", dirobj->d_name);
    file_cnt++;

    // printf("File type: ");
    printf("Size: %ld ", sobj.st_size);
    

    switch (sobj.st_mode & S_IFMT)
    {
    case S_IFBLK:
      printf("block device\n");
      break;
    case S_IFCHR:
      printf("character device\n");
      break;
    case S_IFDIR:
    directory_cnt++;
      // printf("directory\n");
      printf("[D]\n");
      // sprintf(dir_path, "%s/%s", path, dirobj->d_name);
      spaces = spaces + 4;
      traversal(path);
      break;
    case S_IFIFO:
      printf("FIFO/pipe\n");
      break;
    case S_IFLNK:
      // printf("symlink\n");
      printf("[L]\n");
      break;
    case S_IFREG:
      // printf("regular file\n");
      printf("[F]\n");
      if(sobj.st_size > max_size)
      {
        max_size = sobj.st_size;
        strcpy(large_file_name,dirobj->d_name);
      }
      total_size = total_size + sobj.st_size;
      break;
    case S_IFSOCK:
      printf("socket\n");
      break;
    default:
      printf("unknown?\n");
      break;
    }
    // printf("\n");

  }
  spaces = spaces - 4;
  return;
}