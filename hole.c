#include<stdio.h>
#include<stdlib.h> 
#include<fcntl.h>
#include<unistd.h>
int main()
{
int fd;
char filename[] = "hole1.txt";
int file_size = 1024;
fd = open(filename,O_CREAT  | O_WRONLY, S_IRUSR | S_IWUSR);
if(fd == -1)
{
perror("open");
exit(EXIT_FAILURE);
}
if(lseek(fd,file_size - 1,SEEK_SET) == -1)
{
perror("lseek");
close(fd);
exit(EXIT_FAILURE);
}
char data[] = "Hello,this is data at the end of the file.";
ssize_t bytes_written = write(fd, data, sizeof(data) - 1);
if (bytes_written == -1)
{
perror("write");
close(fd);
exit(EXIT_FAILURE);
}
close(fd);
printf("File with a hole created: %s\n", filename);
return 0;
}
