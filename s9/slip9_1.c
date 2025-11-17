#include<stdio.h>
#include<unistd.h>
intmain(){
intpipefds[2];intpid;
intreturnstatus;
charwritemessages[2][20]={"Hi","Hello"};
charreadmessage[20];
returnstatus=pipe(pipefds);
if(returnstatus==-1){
printf("Unabletocreatepipe\n");
return1;
}
printf("Writingtopipe-Message1is%s\n",writemessages[0]);
write(pipefds[1],writemessages[0],sizeof(writemessages[0]));
read(pipefds[0],readmessage,sizeof(readmessage));
printf("Readingfrom pipe–Message1is%s\n",readmessage);
printf("Writingtopipe-Message2is%s\n",writemessages[1]);
write(pipefds[1],writemessages[1],sizeof(writemessages[1]));
read(pipefds[0],readmessage,sizeof(readmessage));
printf("Readingfrom pipe–Message2is%s\n",readmessage);
return0

