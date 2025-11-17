#include<stdio.h>
#include<stdlib.h> 
#include<unistd.h>
#include<sys/stat.h>     
int main(int argc,char *argv[])
{
if(argc !=2)
{
fprintf(stderr,"Usage: %s  <filename>\n",argv[0]);
exit(EXIT_FAILURE);
}
const char *filename=argv[1];
struct stat file_info;
if(stat(filename,&file_info)==-1)
{
perror("stat");
exit(EXIT_FAILURE);
}
if(S_ISREG(file_info.st_mode))
{
printf("%s is a regural file.\n",filename);
}
else if(S_ISDIR(file_info.st_mode))
{
printf("%s is a directory.\n",filename);
}
else if(S_ISLNK(file_info.st_mode))
{
printf("%s is a symbolic link.\n",filename);
}
else if(S_ISFIFO(file_info.st_mode))
{
printf("%s is a named pipe(FIFO).\n",filename);
}
else if(S_ISSOCK(file_info.st_mode))
{
printf("%s is a socket.\n",filename);
}
else if(S_ISCHR(file_info.st_mode))
{
printf("%s is a character special file.\n",filename);
}
else if(S_ISBLK(file_info.st_mode))
{
printf("%s is a block special file.\n",filename);
}
else
{
printf("%s is of unknown file.\n",filename);
}
return 0;
}
