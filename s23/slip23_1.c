#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(int argc, char *argv[]) {
if (argc != 2) {
fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
exit(EXIT_FAILURE);
}
const char *filename = argv[1];
if (access(filename, F_OK) == 0) {
printf("The file '%s' is present in the current directory.\n", filename);
} else {
printf("The file '%s' is not present in the current directory.\n", filename);
}
return 0;
}
