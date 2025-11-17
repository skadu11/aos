//Write a C program that redirects standard output to a file output.txt. (use of dup and open system call).
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
int main() {

int fileDescriptor = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0666);
if (fileDescriptor == -1) {
perror("Error opening file");
exit(EXIT_FAILURE);
}
if (dup2(fileDescriptor, STDOUT_FILENO) == -1) {
perror("Error duplicating file descriptor");
close(fileDescriptor);
exit(EXIT_FAILURE);
}

close(fileDescriptor);

printf("This will be written to output.txt.\n");

if (dup2(STDOUT_FILENO, 1) == -1) {
perror("Error restoring standard output");
exit(EXIT_FAILURE);
}

printf("This will be printed to the console.\n");
return 0;
}
