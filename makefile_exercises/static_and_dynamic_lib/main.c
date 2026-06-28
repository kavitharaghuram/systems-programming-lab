#include<stdio.h>
#include "encodec.h"
int main(){
char input[]="input.txt";
char encoded[]="encoded.txt";
char decoded[]="decoded.txt";
encode_file(input, encoded);
decode_file(encoded, decoded);
return 0;
}
