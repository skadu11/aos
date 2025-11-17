//write a program that illustrate how to execute two commands concurrently with a pipe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
int main() {
int pipe_fd[2]; 
if (pipe(pipe_fd) == -1) {
perror("Pipe creation failed");
exit(EXIT_FAILURE);
}pid_t child_pid1 = fork(); 
if (child_pid1 == -1) {
perror("Fork failed");
exit(EXIT_FAILURE);
}
if (child_pid1 == 0) {

close(pipe_fd[0]); 
dup2(pipe_fd[1], STDOUT_FILENO); 

execlp("ls", "ls", NULL);
perror("Exec failed"); 
exit(EXIT_FAILURE);
}
pid_t child_pid2 = fork(); 
if (child_pid2 == -1) {
perror("Fork failed");
exit(EXIT_FAILURE);
}
if (child_pid2 == 0) {

close(pipe_fd[1]);  process
dup2(pipe_fd[0], STDIN_FILENO); 

execlp("wc", "wc", "-l", NULL);
perror("Exec failed"); 
exit(EXIT_FAILURE);
}
close(pipe_fd[0]); 
close(pipe_fd[1]); 

waitpid(child_pid1, NULL, 0);
waitpid(child_pid2, NULL, 0);
return 0;
}
