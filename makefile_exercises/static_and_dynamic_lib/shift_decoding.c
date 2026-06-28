#include <stdio.h>
#include <stdlib.h>
void decode_file(const char *input, const char *output) {
FILE *fin = fopen(input, "r");
FILE *fout = fopen(output, "w");
if (!fin || !fout) {
perror("File error");
return;
}
char ch;
while ((ch = fgetc(fin)) != EOF) {
fputc(ch - 1, fout); // Reverse shift encoding
}
fclose(fin);
fclose(fout);
}
