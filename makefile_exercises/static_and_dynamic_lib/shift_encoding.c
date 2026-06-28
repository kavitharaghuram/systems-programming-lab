#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void encode_file(const char *input, const char *output) {
FILE *fin = fopen(input, "r");
FILE *fout = fopen(output, "w");
if (!fin || !fout) {
perror("File error");
return;
}
char ch;
while ((ch = fgetc(fin)) != EOF) {
fputc(ch + 1, fout); // Simple shift encoding
}
fclose(fin);
fclose(fout);
}
