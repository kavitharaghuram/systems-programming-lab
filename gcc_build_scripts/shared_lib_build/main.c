#include<stdio.h>
#include "arith.h"
int main(){
 int a, b;
 printf("enter a and b: ");
 scanf("%d %d", &a, &b);
 printf("sum is %d, difference is %d, multiplication is %d, division is %.2f", add(a, b), sub(a, b), mul(a, b), div(a, b));
 
}
