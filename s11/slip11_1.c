//Write a C program to get and set the resource limits such as files, memory associated with a process#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
void printLimits() {
struct rlimit limits;

if (getrlimit(RLIMIT_NOFILE, &limits) == -1) {
perror("getrlimit for RLIMIT_NOFILE failed");
exit(EXIT_FAILURE);
}
printf("Current maximum file descriptors limit: %ld\n", (long)limits.rlim_cur);

if (getrlimit(RLIMIT_STACK, &limits) == -1) {
perror("getrlimit for RLIMIT_STACK failed");
exit(EXIT_FAILURE);
}
printf("Current maximum stack size limit: %ld bytes\n", (long)limits.rlim_cur);
}
void setLimits() {
struct rlimit new_limits;

new_limits.rlim_cur = 1024; 
new_limits.rlim_max = 1024; 
if (setrlimit(RLIMIT_NOFILE, &new_limits) == -1) {
perror("setrlimit for RLIMIT_NOFILE failed");
exit(EXIT_FAILURE);
}
printf("New maximum file descriptors limit set: %ld\n", (long)new_limits.rlim_cur);

new_limits.rlim_cur = 1024 * 1024 * 2; 
if (setrlimit(RLIMIT_STACK, &new_limits) == -1) {
perror("setrlimit for RLIMIT_STACK failed");
exit(EXIT_FAILURE);
}
printf("New maximum stack size limit set: %ld bytes\n", (long)new_limits.rlim_cur);
}
int main() {
printf("Before setting limits:\n");
printLimits();
printf("\nSetting new limits:\n");
setLimits();
printf("\nAfter setting limits:\n");
printLimits();
return 0;
}
