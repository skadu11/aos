//Write a C program to Identify the type (Directory, character device, Block device, Regular file, FIFO or
//pipe, symbolic link or socket) of given file using stat() system call.
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
void identifyFileType(const char *path) {
struct stat fileStat;
// Use stat() to get information about the file
if (stat(path, &fileStat) == -1) {
perror("Error in stat");
return;
}
// Check the file type using st_mode field in the stat structure
if (S_ISREG(fileStat.st_mode)) {
printf("%s is a regular file.\n", path);
} else if (S_ISDIR(fileStat.st_mode)) {
printf("%s is a directory.\n", path);
} else if (S_ISCHR(fileStat.st_mode)) {
printf("%s is a character device.\n", path);
} else if (S_ISBLK(fileStat.st_mode)) {
printf("%s is a block device.\n", path);
} else if (S_ISFIFO(fileStat.st_mode)) {printf("%s is a FIFO or pipe.\n", path);
} else if (S_ISLNK(fileStat.st_mode)) {
printf("%s is a symbolic link.\n", path);
} else if (S_ISSOCK(fileStat.st_mode)) {
printf("%s is a socket.\n", path);
} else {
printf("%s is of unknown type.\n", path);
}
}
int main(int argc, char *argv[]) {
if (argc != 2) {
fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
return 1;
}
const char *filename = argv[1];
identifyFileType(filename);
return 0;
}
