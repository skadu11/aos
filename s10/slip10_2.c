//Generate parent process to write unnamed pipe and will write into it. Also generate child process which
will read from pipe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main() {
int pipe_fd[2];
/
if (pipe(pipe_fd) == -1) {
perror("Pipe creation failed");
exit(EXIT_FAILURE);
}
pid_t child_pid = fork(); 
if (child_pid == -1) {
perror("Fork failed");
exit(EXIT_FAILURE);
}
if (child_pid == 0) {

char buffer[100];
ssize_t bytes_read = read(pipe_fd[0], buffer, sizeof(buffer));
close(pipe_fd[0]); 
if (bytes_read == -1) {
perror("Read from pipe failed");
exit(EXIT_FAILURE);
}
printf("Child received: %.*s\n", (int)bytes_read, buffer);
} else {

close(pipe_fd[0]); 
const char *message = "Hello from parent!";
ssize_t bytes_written = write(pipe_fd[1], message, strlen(message));
close(pipe_fd[1]); 
if (bytes_written == -1) {
perror("Write to pipe failed");
exit(EXIT_FAILURE);
}
printf("Parent sent: %s\n", message);
}
return 0;
}
