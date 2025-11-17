//Display all the files from current directory whose size is greater that n Bytes Where n is accept from
user.
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
void listFilesWithSize(char *path, off_t sizeThreshold) {
DIR *dir;
struct dirent *entry;
struct stat fileStat;

if (dir == NULL) {
perror("Error opening directory");
exit(EXIT_FAILURE);
}
printf("Files larger than %ld Bytes in %s:\n", (long)sizeThreshold, path);

while ((entry = readdir(dir)) != NULL) {

if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
continue;
}

char filePath[256];
snprintf(filePath, sizeof(filePath), "%s/%s", path, entry->d_name);

if (stat(filePath, &fileStat) == -1) {
perror("Error getting file information");
exit(EXIT_FAILURE);
}

if (S_ISREG(fileStat.st_mode) && fileStat.st_size > sizeThreshold) {
printf("%s - %ld Bytes\n", entry->d_name, (long)fileStat.st_size);
}
}

closedir(dir);
}
int main() {
char path[256];
off_t sizeThreshold;
printf("Enter the directory path: ");
scanf("%s", path);

printf("Enter the size threshold in Bytes: ");
scanf("%ld", &sizeThreshold);

listFilesWithSize(path, sizeThreshold);
return 0;
}
