#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
int main(int argc, char *argv[]) {
if (argc < 2) {
fprintf(stderr, "Usage: %s <file1> <file2> ... <fileN>\n", argv[0]);
exit(EXIT_FAILURE);
}
for (int i = 1; i < argc; i++) {
const char *filename = argv[i];
struct stat file_info;if (stat(filename, &file_info) == -1) {
perror("stat");
continue; // Skip to the next file on error
}
printf("File: %s\n", filename);
printf("Inode Number: %ld\n", (long)file_info.st_ino);
printf("---------------\n");
}
return 0;
}
