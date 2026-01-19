#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/types.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
  DIR *dobj_s = NULL;
  DIR *dobj_d = NULL;
  int iRet = 0;
  int fd1 = 0, fd2 = 0;
  struct dirent *dirobj;
  char src_path[256];
  char dest_path[256];
  char buffer[1024] = {0};

  if (argc < 3)
  {
    printf("Usage: %s <Source Directory name> <Destination File Name>\n", argv[0]);
    return -1;
  }

  dobj_s = opendir(argv[1]);
  if(dobj_s == NULL)
  {
    perror("Error opening source directory:");
    return -1;
  }
  dobj_d = opendir(argv[2]);
  if(dobj_d == NULL)
  {
    perror("Error opening source directory:");
    if(errno == ENOENT)
    {
      printf("creating new directory\n");
      iRet = mkdir(argv[2],0777);
      if(iRet == -1)
      {
        perror("Cannot create directory: ");
        return -1;
      }
      printf("Directory created\n");
    }
  }

  while ((dirobj = readdir(dobj_s))!= NULL)
  {
    printf("File name: %s\n", dirobj->d_name);
    if((strcmp(dirobj->d_name, ".") == 0 )|| (strcmp(dirobj->d_name, "..") == 0))
    {
     continue;
    }
    if(dirobj->d_type == DT_REG)
    {
      sprintf(src_path,"%s/%s", argv[1], dirobj->d_name);
      printf("Source File name: %s\n", src_path);
      printf("Regular File name: %s\n", dirobj->d_name);
      sprintf(dest_path,"%s/%s", argv[2], dirobj->d_name);
      printf("Destination File name: %s\n", dest_path);

      fd1 = open(src_path,O_RDONLY);
      if(fd1!= -1)
      {
        while((iRet = read(fd1,buffer,sizeof(buffer)))>0)
        {
          printf("%s\n",buffer);
          fd2 = open(dest_path, O_WRONLY | O_CREAT, 0777);
          if(fd2!=-1)
          {
            iRet = write(fd2,buffer,iRet);
            if(iRet == -1)
            {
              printf("While writting in: %s = %s\n", dest_path, strerror(errno));
            }
          }
          else
          {
            printf("While opening destination file in %s = %s\n", dest_path, strerror(errno));
          }
          close(fd2);
        }
      }
      else
      {
        printf("While opening source file in %s = %s\n", dirobj->d_name, strerror(errno));
      }
      close(fd1);
    }
    else
    {
      printf("%s is not regular file\n",dirobj->d_name);
    }
    
  }
  

  

  return 0;
}


