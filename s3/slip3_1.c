Q.1
Print the type of file and inode number where file name accepted through 
Command Line 
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
void printInodeAndType(const char *filename)
{
 struct stat fileStat;
 if (stat(filename, &fileStat) == -1) 
 {
 perror("Error getting file information");
 return;
 }
 printf("File: %s\n", filename);
 printf("Inode Number: %ld\n", (long)fileStat.st_ino);
 if (S_ISREG(fileStat.st_mode)) 
 {
 printf("File Type: Regular File\n");
 }
else if (S_ISDIR(fileStat.st_mode)) 
 {
 printf("File Type: Directory\n");
 } 
else if (S_ISCHR(fileStat.st_mode)) 
{
 printf("File Type: Character Device\n");
} 
else if (S_ISBLK(fileStat.st_mode)) 
{
 printf("File Type: Block Device\n");
}
else if (S_ISFIFO(fileStat.st_mode)) 
{
 printf("File Type: FIFO/Named Pipe\n");
}
else if (S_ISLNK(fileStat.st_mode)) 
{
 printf("File Type: Symbolic Link\n");
}
else if (S_ISSOCK(fileStat.st_mode)) 
{
 printf("File Type: Socket\n");
} 
else 
{
 printf("File Type: Unknown\n");
}
 printf("\n");
}
int main(int argc, char *argv[]) 
{
 if (argc < 2) {
 fprintf(stderr, "Usage: %s file1 file2 ... fileN\n", argv[0]);
 return EXIT_FAILURE;
 }
 for (int i = 1; i < argc; i++) 
 {
 printInodeAndType(argv[i]);
 }
 return EXIT_SUCCESS;
}