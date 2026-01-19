#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>
void ls_clone(char *dirname)
{
    DIR *dobj;
    struct dirent *dirobj;
    struct stat sobj;
    char path[256];
    int iRet = 0;
    char *time_str;

    printf("%s\n", dirname);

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
        printf("File name: %s\n", dirobj->d_name);

        printf("File type:");

        switch (sobj.st_mode & S_IFMT)
        {
        case S_IFBLK:
            printf("block device\n");
            break;
        case S_IFCHR:
            printf("character device\n");
            break;
        case S_IFDIR:
            printf("directory\n");
            break;
        case S_IFIFO:
            printf("FIFO/pipe\n");
            break;
        case S_IFLNK:
            printf("symlink\n");
            break;
        case S_IFREG:
            printf("regular file\n");
            break;
        case S_IFSOCK:
            printf("socket\n");
            break;
        default:
            printf("unknown?\n");
            break;
        }
        printf("Size: %ld\n", sobj.st_size);
        printf("Permissions: ");
        printf((sobj.st_mode & S_IRUSR) ? "r" : "-");
        printf((sobj.st_mode & S_IWUSR) ? "w" : "-");
        printf((sobj.st_mode & S_IXUSR) ? "x" : "-");
        printf((sobj.st_mode & S_IRGRP) ? "r" : "-");
        printf((sobj.st_mode & S_IWGRP) ? "w" : "-");
        printf((sobj.st_mode & S_IXGRP) ? "x" : "-");
        printf((sobj.st_mode & S_IROTH) ? "r" : "-");
        printf((sobj.st_mode & S_IWOTH) ? "w" : "-");
        printf((sobj.st_mode & S_IXOTH) ? "x" : "-");
        printf("\n");

        // Convert time to human-readable format
        time_str = ctime(&sobj.st_mtime);

        printf("Last modified time: %s\n\n", time_str);
    }
}
int main(int argc, char *argv[])
{
    /* Validate arguments */
    if (argc < 2)
    {
        printf("Usage: %s <Directory Path>\n", argv[0]);
        return -1;
    }

    ls_clone(argv[1]);
    return 0;
}