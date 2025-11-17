#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<dirent.h>
int main(int argc,char *argv[])
{
if(argc !=2)
{
printf("Usage:%s <prefix>\n",argv[0]);
return 1;
}
char *prefix = argv[1];
int prefix_length = strlen(prefix);
DIR *dir;
struct dirent *entry;
if((dir = opendir(" . "))==NULL)
{
perror("opendir");
return 1;
}
printf("Files starting with '%s' in the current directory.\n",prefix);
while((entry = readdir(dir))!=NULL)
{
if(strncmp(entry->d_name,prefix,prefix_length)==0)
{
printf(" %s \n",entry->d_name);
}
}
closedir(dir);
return 0;
}
