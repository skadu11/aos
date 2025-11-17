#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<dirent.h>
int main()
{
DIR *dir;
struct dirent *entry;
int fileCount = 0;
if((dir = opendir(" . "))==NULL)
{
perror("opendir");
return 1;
}
printf("File in the current directory:\n");
while((entry = readdir(dir))!=NULL)
{
if(entry->d_type == DT_REG)
{
printf("%s\n",entry->d_name);
fileCount++;
}
}
closedir(dir);
return 0;
}
