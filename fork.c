#include<stdio.h>
#include<stdlib.h> 
#include<fcntl.h>
#include<error.h>
#include<unistd.h>
#include<sys/stat.h>     
#include<string.h>
int main()
{
int pid,total;
if((pid=fork())<0)
{
perror("fork");
exit(1);
}
if(pid==0)
{
signal(SIGHUP,sighup);
signal(SIGINT,sigint);
signal(SIGQUIT,sigquit);
for(;;);
}
int n1=fork();
int n2=fork();
int n=fork();
if(n1>0&&n2>0)
{
printf("Parent\n");
printf("%d%d\n",n1,n2);
printf("myidis%d\n",getpid());
}
else if(n1==0&&n2>0)
{
printf("Firstchild\n");
printf("%d%d\n",n1,n2);
printf("myidis%d\n",getpid());
}
else if(n1>0&&n2==0)
{
printf("Secondchild\n");
printf("%d%d\n",n1,n2);
printf("myidis%d\n",getpid());
}
else
{
printf("Thirdchild\n");
printf("%d%d\n",n1,n2);
printf("myidis%d\n",getpid());
}
return 0;
total=n+n1+n2;
printf("%d",total);
kill(pid,SIGQUIT);
}
