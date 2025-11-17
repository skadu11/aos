Write a C program to implement the following unix/linux command (use fork, pipe and exec system

#include<stdio.h>
#include<stdlib.h>
#include<fcntl.h>
#include<errno.h>
#include<sys/wait.h>
#include<unistd.h>
intmain()
{
intpid=fork();
intfd=create("op.txt",S_IRWXU);
if(pid!=0&&pid!=-1)
{
close(1);
dup(fd);
execlp("ls","ls","-l",NULL);
close(fd);
}
}

