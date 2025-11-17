Q.2
Write a C program which creates a child process to run linux/ unix command or 
any user defined program. The parent process set the signal handler for death of 
child signal and Alarm signal. If a child process does not complete its execution 
in 5 second then parent process kills child process.
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
void childHandler(int signum) 
{
 if (signum == SIGCHLD) 
{
 printf("Child process has terminated.\n");
 }
}
void alarmHandler(int signum) 
{
 if (signum == SIGALRM) 
{
 printf("Timeout: Child process took too long. Killing the child.\n");
 exit(EXIT_FAILURE);
 }
}
int main() {
 pid_t childPid;
 // Register the signal handler for SIGCHLD
 if (signal(SIGCHLD, childHandler) == SIG_ERR) 
{
 perror("Failed to register SIGCHLD handler");
 return EXIT_FAILURE;
 }
 // Register the signal handler for SIGALRM
 if (signal(SIGALRM, alarmHandler) == SIG_ERR) 
{
 perror("Failed to register SIGALRM handler");
 return EXIT_FAILURE;
 }
 // Fork a child process
 if ((childPid = fork()) < 0) 
{
 perror("Fork failed");
 return EXIT_FAILURE;
 } else if (childPid == 0) 
{
 // Child process
 // Execute the command (replace "ls" with your desired command)
 execlp("ls", "ls", "-l", NULL);
 perror("execlp failed");
 exit(EXIT_FAILURE);
 } else {
 // Parent process
 // Set an alarm for 5 seconds
 alarm(5);
 // Wait for the child to complete
 waitpid(childPid, NULL, 0);
 // Disable the alarm
 alarm(0);
 printf("Parent process exiting.\n");
 }
 return EXIT_SUCCESS;
}
